#include <switch.h>
#include <string>
#include <algorithm>
#include <filesystem>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <atomic>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace SwitchFS {

static bool s_romfs_mounted = false;

bool Initialize() {
    Result rc = romfsInit();
    if (R_SUCCEEDED(rc)) {
        s_romfs_mounted = true;
        printf("[SwitchFS] RomFS mounted successfully.\n");
        return true;
    }
    printf("[SwitchFS] Warning: Failed to mount RomFS (0x%x). Fallback to SD card.\n", rc);
    return false;
}

void Shutdown() {
    if (s_romfs_mounted) {
        romfsExit();
        s_romfs_mounted = false;
    }
}

std::string ResolvePath(const std::string& inputPath) {
    std::string path = inputPath;
    // Replace Windows backslashes with forward slashes
    std::replace(path.begin(), path.end(), '\\', '/');

    // Remove leading slash if present
    if (!path.empty() && path[0] == '/') {
        path = path.substr(1);
    }

    // Try RomFS first if available
    std::string candidateRomfs = "romfs:/" + path;
    if (std::filesystem::exists(candidateRomfs)) {
        return candidateRomfs;
    }

    // Try relative SD card path: sdmc:/switch/soulcalibur2/
    std::string candidateSD = "sdmc:/switch/soulcalibur2/" + path;
    if (std::filesystem::exists(candidateSD)) {
        return candidateSD;
    }

    // Case-insensitive lookup fallback
    std::filesystem::path p(candidateRomfs);
    std::filesystem::path parent = p.parent_path();
    std::string filename = p.filename().string();

    if (std::filesystem::exists(parent)) {
        for (const auto& entry : std::filesystem::directory_iterator(parent)) {
            if (strcasecmp(entry.path().filename().string().c_str(), filename.c_str()) == 0) {
                return entry.path().string();
            }
        }
    }

    return candidateRomfs;
}

} // namespace SwitchFS

extern "C" {
extern uint32_t sc2_scene;

void *__real_CreateFileA(
    const char *lpFileName,
    uint32_t dwDesiredAccess,
    uint32_t dwShareMode,
    void *lpSecurityAttributes,
    uint32_t dwCreationDisposition,
    uint32_t dwFlagsAndAttributes,
    void *hTemplateFile);

int __real_ReadFile(
    void *hFile, void *lpBuffer, uint32_t nNumberOfBytesToRead,
    uint32_t *lpNumberOfBytesRead, void *lpOverlapped);

int __real_CloseHandle(void *hObject);
uint32_t __real_GetFileAttributesA(const char *lpFileName);

namespace {
std::mutex g_olk_mtx;
std::unordered_set<void *> g_olk_handles;
std::atomic<uint64_t> s_last_disc_io_tick{0};
std::atomic<uint64_t> s_olk_ticks{0};
std::atomic<uint32_t> s_olk_calls{0};
std::atomic<uint64_t> s_olk_bytes{0};

bool isOlkRead(const char *path, uint32_t access) {
    if (!path || (access & 0x40000000u) != 0u) return false;
    return (std::strstr(path, "guests.olk") != nullptr ||
            std::strstr(path, "root.olk") != nullptr);
}

bool isDiscAssetRead(const char *path, uint32_t access) {
    if (!path || (access & 0x40000000u) != 0u) return false;
    return isOlkRead(path, access) ||
           std::strstr(path, "bgm.afs") != nullptr ||
           std::strstr(path, "movie.afs") != nullptr;
}

class OlkSelectCache {
public:
    struct Cell {
        uint64_t offset = 0;
        uint32_t size = 0;
        std::vector<uint8_t> data;
    };

    ~OlkSelectCache() {
        stop_ = true;
        if (worker_.joinable()) worker_.join();
    }

    void maybeStart(const std::string &path) {
        if (path.empty() || started_.load(std::memory_order_acquire)) return;
        std::lock_guard<std::mutex> lk(start_mtx_);
        if (started_.load(std::memory_order_relaxed)) return;
        started_.store(true, std::memory_order_release);
        worker_ = std::thread([this, path]() { preloadWorker(path); });
    }

    bool isReady() const { return ready_.load(std::memory_order_acquire); }

    bool tryRead(uint64_t off, void *dst, uint32_t len) const {
        if (!dst || len == 0) return false;
        return ready_.load(std::memory_order_acquire) && readFrom(cells_, off, dst, len);
    }

    /* The /4 entry (a character's slot) at an offset of the file, or -1 */
    int entryAt(uint64_t off) const {
        if (!table_ready_.load(std::memory_order_acquire)) return -1;
        for (size_t i = 0; i < table_.size(); ++i) {
            if (off >= table_[i].first && off < table_[i].first + table_[i].second) return (int)i;
        }
        return -1;
    }

private:
    static bool readFrom(const std::vector<Cell> &cells, uint64_t off, void *dst, uint32_t len) {
        // Binary search by offset
        size_t lo = 0, hi = cells.size();
        while (lo < hi) {
            size_t mid = lo + (hi - lo) / 2u;
            if (cells[mid].offset <= off) lo = mid + 1u;
            else hi = mid;
        }
        if (lo == 0) return false;
        const Cell &c = cells[lo - 1u];
        if (off < c.offset || off + (uint64_t)len > c.offset + (uint64_t)c.data.size()) return false;
        std::memcpy(dst, c.data.data() + (off - c.offset), len);
        return true;
    }

    static uint32_t readLe32(const uint8_t *p) {
        uint32_t v;
        std::memcpy(&v, p, 4);
        return v;
    }

    static bool readOlnkHeader(FILE *f, uint64_t base, uint32_t &out_count, uint32_t &out_hdr,
                               std::vector<std::pair<uint32_t, uint32_t>> &out_entries) {
        uint8_t head[32];
        if (std::fseek(f, (long)base, SEEK_SET) != 0 || std::fread(head, 1, 32, f) != 32) return false;
        if (std::memcmp(head + 4, "olnk", 4) != 0) return false;
        out_count = readLe32(head + 0);
        out_hdr = readLe32(head + 16);
        if (out_count == 0 || out_count > 4096) return false;
        std::vector<uint8_t> idx((size_t)out_count * 16u);
        if (std::fread(idx.data(), 1, idx.size(), f) != idx.size()) return false;
        out_entries.resize(out_count);
        for (uint32_t i = 0; i < out_count; ++i) {
            out_entries[i].first = readLe32(idx.data() + i * 16u);
            out_entries[i].second = readLe32(idx.data() + i * 16u + 4u);
        }
        return true;
    }

    void preloadWorker(std::string path) {
        FILE *f = std::fopen(path.c_str(), "rb");
        if (!f && path[0] == '/') {
            std::string sdmc = std::string("sdmc:") + path;
            f = std::fopen(sdmc.c_str(), "rb");
            if (f) path = std::move(sdmc);
        }
        if (!f) return;

        uint32_t c0 = 0, h0 = 0;
        std::vector<std::pair<uint32_t, uint32_t>> e0;
        if (!readOlnkHeader(f, 0, c0, h0, e0) || c0 <= 4 || e0[4].second == 0) {
            std::fclose(f);
            return;
        }
        uint64_t b4 = (uint64_t)h0 + e0[4].first;
        uint32_t c4 = 0, h4 = 0;
        std::vector<std::pair<uint32_t, uint32_t>> e4;
        if (!readOlnkHeader(f, b4, c4, h4, e4) || c4 <= 46) {
            std::fclose(f);
            return;
        }

        const uint64_t data4 = b4 + (uint64_t)h4;
        table_.reserve(c4);
        for (const auto &e : e4) table_.emplace_back(data4 + e.first, e.second);
        table_ready_.store(true, std::memory_order_release);

        // Every character's first costume as the select screen shows it: slot 8, or 0 without one. (The others loaded
        // ahead too made changing one slower, not faster: 0.7.5 to 0.7.8.)
        load(f, data4, c4, e4, 0u, 1u, cells_);
        std::fclose(f);
        if (!stop_ && !cells_.empty()) ready_.store(true, std::memory_order_release);
    }

    /* Costumes `first` up to `last` (not included) of every character into `out`, sorted by offset. */
    void load(FILE *f, uint64_t data4, uint32_t c4, const std::vector<std::pair<uint32_t, uint32_t>> &e4,
              uint32_t first, uint32_t last, std::vector<Cell> &out) {
        std::vector<Cell> loaded;
        const uint32_t num_chars = (c4 - 46u) / 39u;
        size_t total_bytes = 0;
        const uint64_t t0 = armGetSystemTick();
        for (uint32_t b = 0; b < num_chars && !stop_; ++b) {
            const uint32_t base_ci = 46u + 39u * b;
            const uint32_t use_k = (e4[base_ci + 8u].second > 0u) ? 8u : 0u;
            for (uint32_t costume = first; costume < last && !stop_; ++costume) {
                const uint32_t off = e4[base_ci + use_k + costume].first;
                const uint32_t sz = e4[base_ci + use_k + costume].second;
                if (sz == 0u) continue;
                const uint32_t aligned_sz = (sz + 2047u) & ~2047u;

                Cell cell;
                cell.offset = data4 + (uint64_t)off;
                cell.size = aligned_sz;
                cell.data.resize(aligned_sz);
                if (std::fseek(f, (long)cell.offset, SEEK_SET) != 0) continue;
                static constexpr size_t kChunk = 131072u; // 128 KB chunks to avoid starving game I/O
                size_t got_tot = 0;
                while (!stop_ && got_tot < aligned_sz) {
                    const size_t want = std::min(kChunk, (size_t)aligned_sz - got_tot);
                    const size_t got = std::fread(cell.data.data() + got_tot, 1, want, f);
                    if (got == 0) break;
                    got_tot += got;
                    svcSleepThread(500000ULL); // 0.5 ms yield
                }
                if (got_tot >= sz) {
                    cell.data.resize(got_tot);
                    total_bytes += got_tot;
                    loaded.push_back(std::move(cell));
                }
            }
        }
        if (stop_) return;
        std::sort(loaded.begin(), loaded.end(), [](const Cell &a, const Cell &b) { return a.offset < b.offset; });
        out.swap(loaded);
        printf("[OlkSelectCache] Preloaded %zu costumes (%u to %u; %.2f MB) in %.2fs\n", out.size(), first, last - 1u,
               (double)total_bytes / (1024.0 * 1024.0), (double)(armGetSystemTick() - t0) / 19200000.0);
    }

    std::mutex start_mtx_;
    std::atomic<bool> started_{false};
    std::atomic<bool> stop_{false};
    std::atomic<bool> ready_{false};
    std::thread worker_;
    std::vector<Cell> cells_;
    std::vector<std::pair<uint64_t, uint32_t>> table_; // /4's entries: where in the file, and their size
    std::atomic<bool> table_ready_{false};
};

OlkSelectCache g_select_cache;
std::string g_olk_path;

/* The game opens guests.olk again for every costume it reads, and opening it on the SD card takes 40 to 130 ms (several
   look-ups of the path, then the file itself). A handle the game closes is kept for its next opening instead; one is
   never lent twice at a time, so each keeps its own place in the file. */
class OlkHandlePool {
public:
    void *take(const char *path, uint32_t access, uint32_t disposition, uint32_t flags) {
        if (disposition != 3u) return nullptr; // OPEN_EXISTING
        for (size_t i = 0; i < idle_.size(); ++i) {
            const auto known = lent_.find(idle_[i]);
            if (known == lent_.end() || known->second.path != path || known->second.access != access ||
                known->second.flags != flags) continue;
            void *handle = idle_[i];
            if (lseek(*(const int *)handle, 0, SEEK_SET) != 0) return nullptr;
            idle_.erase(idle_.begin() + (ptrdiff_t)i);
            return handle;
        }
        return nullptr;
    }
    void opened(void *handle, const char *path, uint32_t access, uint32_t flags) { lent_[handle] = {path, access, flags}; }
    /* True when the handle is kept; false when it is to be closed for real. */
    bool give(void *handle) {
        const auto known = lent_.find(handle);
        if (known == lent_.end()) return false;
        for (void *idle : idle_) if (idle == handle) return true;
        if (idle_.size() < 4u) { idle_.push_back(handle); return true; }
        lent_.erase(known);
        return false;
    }
    bool holds(const char *path) const {
        for (const auto &known : lent_) if (known.second.path == path) return true;
        return false;
    }
private:
    struct Opened { std::string path; uint32_t access; uint32_t flags; };
    std::unordered_map<void *, Opened> lent_;
    std::vector<void *> idle_;
};
OlkHandlePool g_olk_pool; // under g_olk_mtx
uint32_t g_olk_attributes = 0u; // of the file, while the pool holds it

void logSlowOpen(const char *what, uint64_t since) {
    static std::atomic<uint32_t> s_slow_opens{0};
    const uint64_t dt = armGetSystemTick() - since;
    if (dt > 76800ULL && s_slow_opens.fetch_add(1, std::memory_order_relaxed) < 100u)
        printf("[SlowOpen] scene=%u %s %.1fms\n", sc2_scene, what, (double)dt / 19200.0);
}
} // namespace

uint64_t SwitchFS_LastDiscIoTick(void) {
    return s_last_disc_io_tick.load(std::memory_order_acquire);
}

/* On Nintendo Switch (libnx sdmc:), stat()/fstat() does not provide unique
   st_ino values across files, so win32_compat.c's (st_dev, st_ino) sharing
   check falsely collides save-file writes against open read-only disc files
   (e.g. guests.olk / movie.afs) and returns ERROR_SHARING_VIOLATION (0xc0000043).
   Guest-level sharing for profile paths is still enforced by kernel_file.c's
   profile_sharing_conflict() using host_path. */
void *__wrap_CreateFileA(
    const char *lpFileName,
    uint32_t dwDesiredAccess,
    uint32_t dwShareMode,
    void *lpSecurityAttributes,
    uint32_t dwCreationDisposition,
    uint32_t dwFlagsAndAttributes,
    void *hTemplateFile)
{
    const uint32_t share_all = dwShareMode | 0x7u; /* FILE_SHARE_READ | WRITE | DELETE */
    const bool olk = isOlkRead(lpFileName, dwDesiredAccess);
    if (olk) {
        std::lock_guard<std::mutex> lk(g_olk_mtx);
        if (void *kept = g_olk_pool.take(lpFileName, dwDesiredAccess, dwCreationDisposition, dwFlagsAndAttributes)) {
            g_olk_handles.insert(kept);
            return kept;
        }
    }
    const uint64_t open_from = armGetSystemTick();
    void *res = __real_CreateFileA(
        lpFileName, dwDesiredAccess, share_all,
        lpSecurityAttributes, dwCreationDisposition,
        dwFlagsAndAttributes, hTemplateFile);
    if (olk) logSlowOpen("open", open_from);
    if (lpFileName && (dwDesiredAccess & 0x40000000u) != 0u &&
        (strstr(lpFileName, "sc2_") != nullptr || strstr(lpFileName, "SaveMeta") != nullptr)) {
        printf("[SwitchFS] Save write CreateFileA('%s', disp=%u, orig_share=0x%x) -> %p\n",
               lpFileName, dwCreationDisposition, dwShareMode, res);
    }
    if (res != (void *)(intptr_t)-1 && isDiscAssetRead(lpFileName, dwDesiredAccess)) {
        s_last_disc_io_tick.store(armGetSystemTick(), std::memory_order_release);
        if (olk) {
            std::lock_guard<std::mutex> lk(g_olk_mtx);
            g_olk_handles.insert(res);
            g_olk_pool.opened(res, lpFileName, dwDesiredAccess, dwFlagsAndAttributes);
            if (g_olk_path.empty()) g_olk_path = lpFileName;
        }
    }
    return res;
}

int __wrap_CloseHandle(void *hObject) {
    {
        std::lock_guard<std::mutex> lk(g_olk_mtx);
        if (g_olk_handles.erase(hObject) != 0u && g_olk_pool.give(hObject)) return 1;
    }
    return __real_CloseHandle(hObject);
}

/* (asked by the kernel before every opening) */
uint32_t __wrap_GetFileAttributesA(const char *lpFileName) {
    const bool olk = isOlkRead(lpFileName, 0u);
    if (olk) {
        std::lock_guard<std::mutex> lk(g_olk_mtx);
        if (g_olk_attributes != 0u && g_olk_pool.holds(lpFileName)) return g_olk_attributes;
    }
    const uint64_t from = armGetSystemTick();
    const uint32_t attributes = __real_GetFileAttributesA(lpFileName);
    if (olk) {
        logSlowOpen("look-up", from);
        if (attributes != 0xffffffffu) {
            std::lock_guard<std::mutex> lk(g_olk_mtx);
            g_olk_attributes = attributes;
        }
    }
    return attributes;
}

int __wrap_ReadFile(
    void *hFile, void *lpBuffer, uint32_t nNumberOfBytesToRead,
    uint32_t *lpNumberOfBytesRead, void *lpOverlapped)
{
    bool is_olk = false;
    std::string olk_path_copy;
    {
        std::lock_guard<std::mutex> lk(g_olk_mtx);
        is_olk = (g_olk_handles.find(hFile) != g_olk_handles.end());
        if (is_olk && sc2_scene != 0u && !g_olk_path.empty()) {
            olk_path_copy = g_olk_path;
        }
    }
    if (is_olk) {
        if (!olk_path_copy.empty()) {
            g_select_cache.maybeStart(olk_path_copy);
        }
        if (!lpOverlapped && g_select_cache.isReady() && hFile != nullptr && hFile != (void *)(intptr_t)-1) {
            int fd = *(const int *)hFile;
            off_t cur = lseek(fd, 0, SEEK_CUR);
            if (cur >= 0 && g_select_cache.tryRead((uint64_t)cur, lpBuffer, nNumberOfBytesToRead)) {
                lseek(fd, (off_t)(cur + (off_t)nNumberOfBytesToRead), SEEK_SET);
                if (lpNumberOfBytesRead) *lpNumberOfBytesRead = nNumberOfBytesToRead;
                return 1;
            }
        }
        s_last_disc_io_tick.store(armGetSystemTick(), std::memory_order_release);
    }

    const off_t read_at = is_olk && !lpOverlapped && hFile != nullptr && hFile != (void *)(intptr_t)-1
        ? lseek(*(const int *)hFile, 0, SEEK_CUR) : (off_t)-1;
    uint64_t t0 = is_olk ? armGetSystemTick() : 0;
    int ok = __real_ReadFile(hFile, lpBuffer, nNumberOfBytesToRead, lpNumberOfBytesRead, lpOverlapped);
    if (is_olk) {
        uint64_t dt = armGetSystemTick() - t0;
        uint32_t got = (ok && lpNumberOfBytesRead) ? *lpNumberOfBytesRead : 0u;
        // (what a hitch waited for: slot n of character k is /4 entry 46 + 39k + n)
        static std::atomic<uint32_t> s_slow_reads{0};
        if (dt > 76800ULL && read_at >= 0 && s_slow_reads.fetch_add(1, std::memory_order_relaxed) < 400u) {
            const int entry = g_select_cache.entryAt((uint64_t)read_at);
            printf("[SlowRead] scene=%u %.1fms %uKB at %llu", sc2_scene, (double)dt / 19200.0, got / 1024u,
                   (unsigned long long)read_at);
            if (entry >= 46) printf(" /4/%d: character block %d, slot %d\n", entry, (entry - 46) / 39, (entry - 46) % 39);
            else printf(entry >= 0 ? " /4/%d\n" : " (entry %d)\n", entry);
        }
        s_olk_ticks.fetch_add(dt, std::memory_order_relaxed);
        s_olk_calls.fetch_add(1, std::memory_order_relaxed);
        s_olk_bytes.fetch_add((uint64_t)got, std::memory_order_relaxed);
        s_last_disc_io_tick.store(armGetSystemTick(), std::memory_order_release);
    }
    return ok;
}

void SwitchFS_TakeReadPerf(uint64_t *ticks, uint32_t *calls, uint64_t *bytes) {
    *ticks = s_olk_ticks.exchange(0, std::memory_order_acq_rel);
    *calls = s_olk_calls.exchange(0, std::memory_order_acq_rel);
    *bytes = s_olk_bytes.exchange(0, std::memory_order_acq_rel);
}
}
