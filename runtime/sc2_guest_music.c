/* The Legend of Zelda's theme for Link, as the GameCube plays it.

   0xF0360(request) starts the music: the request's low byte (1 to 16: a stage's music, else drawn), 4 the destined
   battle's (its track by the final boss's form for the pair, 0x528E0: 0x37-0x39, or 0x1E), 0x8026 and others their
   own. It plays the track it picks from bgm.afs with ADXT_StartAfs (0x10C860, on the handle at 0x604630).
   The GameCube's (0x8007E660) is the same, then, before it plays, puts its track 66 (the theme) in the track's place
   when Link fights, by the mode ([0x398940 + 0x1E], or 3 when [+0x12] is set; the players at [+0xC4] and [+0xC8],
   the second the player's in the one-player modes (0x45DC0), their characters at +0x62):
     Arcade (1): the player is Link in the destined battle (0x52E70 here, 0x800B5CC8 there);
     modes 2 (Time Attack), 6 (Survival), 7 and 14: the player is Link and the request's low byte is 1;
     modes 3, 8, 10 and 12: either player is Link and the request's low byte is 1;
     the Exhibition Theater (9) and Character Profiles (15): either fighter is Link, whatever the request.
   Not for Inferno: the scene he appears in (0x3B950, request 0x8026) comes while the destined battle is still the
   fight, and his own music is to be heard there and as he fights.
   The Xbox's bgm.afs has no such track (its tracks from 65 on are the GameCube's from 67), and its destined battle
   for Link's form (9) takes the default, 0x1E. The guests' file has the GameCube's track (tools/guests/roster.py); here the same choice plays it from guest memory (ADXT_StartMem2, 0x10C930) where the
   GameCube's plays its track, the rest as the original does.

   The other track only the GameCube has, 65 (3.5 seconds), is Link's when he wins. The step after a fight's replay (5,
   0x3A570) shows the winner, and 0x359E0 plays its music with 0xF05A0(track): 6, or Weapon Master's own. For Link the
   guests' file's tune (LINK_WIN) plays in place of 6. */
#include "sc2_hooks.h"
#include "sc2_guest.h"
#include "kernel_abi.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

extern void sub_000F0360(void);
extern void sub_000F05A0(void);
extern uint32_t recomp_kernel_allocate_pool(uint32_t size);

enum {
    STATE = 0x00398940u,     /* the mode at +0x1E, the players at +0xC4 and +0xC8 */
    ADXT_HANDLE = 0x00604630u,
    LINK = 27u,
    INFERNO = 19u,
    INFERNO_APPEARS = 0x8026u, /* the request of the scene Inferno appears in */
    WINNER = 0x00398A08u,    /* the last fight's winner's record: the character at +0x58 */
    WINNER_MUSIC = 6u,
    WINNER_RETURN = 0x00035A56u, /* where 0x359E0 calls 0xF05A0 from */
};

/* a tune's copy in guest memory, once it has played */
typedef struct {
    uint32_t at, size;
} Tune;
static Tune theme, win;

static uint32_t call_guest(uint32_t address, const uint32_t *args, unsigned count)
{
    const RecompRegisters saved = recomp_runtime.registers;
    kernel_call_guest(address, args, count);
    const uint32_t result = recomp_runtime.registers.eax;
    recomp_runtime.registers = saved;
    return result;
}

/* Plays an ADX stream from guest memory on the music's handle, as 0xF0360 and 0xF05A0 play a track. False: no room. */
static bool play(Tune *tune, const uint8_t *bytes, uint32_t size, const char *name)
{
    if (tune->at == 0u) {
        tune->at = recomp_kernel_allocate_pool(size);
        if (tune->at == 0u) {
            fprintf(stderr, "recomp sc2: no room for %s (%u bytes)\n", name, size);
            return false;
        }
        memcpy(recomp_memory(tune->at, size), bytes, size);
        tune->size = size;
    }
    fprintf(stderr, "recomp sc2: music: %s\n", name);
    const uint32_t handle = *recomp_memory_u32(ADXT_HANDLE);
    const uint32_t stop[] = {handle, 1u}, start[] = {handle, tune->at, tune->size}, fade[] = {2u, 0x3F800000u};
    call_guest(0x10AF90u, stop, 2u);
    call_guest(0x10C930u, start, 3u);
    *recomp_memory_u32(0x0055C1DCu) = 2u;
    call_guest(0xEE510u, fade, 2u);
    return true;
}

static bool fights(uint32_t player_slot, uint32_t character)
{
    const uint32_t player = *recomp_memory_u32(STATE + player_slot);
    return player != 0u && *(const int16_t *)(const void *)recomp_memory(player + 0x62u, 2u) == (int16_t)character;
}

static bool theme_wanted(uint32_t request)
{
    if (!sc2_guest_loaded(LINK)) return false;
    uint32_t mode = (uint32_t)(int32_t) * (const int16_t *)(const void *)recomp_memory(STATE + 0x1Eu, 2u);
    if (*recomp_memory(STATE + 0x12u, 1u) != 0u) mode = 3u;
    const bool first = (request & 0xFFu) == 1u;
    const bool player = fights(0xC8u, LINK), either = player || fights(0xC4u, LINK);
    const bool inferno = request == INFERNO_APPEARS || fights(0xC4u, INFERNO);
    switch (mode) {
    case 1: return player && !inferno && call_guest(0x52E70u, NULL, 0u) != 0u;
    case 2: case 6: case 7: case 14: return player && !inferno && first;
    case 3: case 8: case 10: case 12: return either && first;
    case 9: case 15: return either;
    default: return false;
    }
}

static void music_start(void)
{
    uint32_t size = 0u;
    const uint8_t *bytes = theme_wanted(*recomp_memory_u32(recomp_runtime.registers.esp + 4u)) ? sc2_guest_link_theme(&size) : NULL;
    if (bytes == NULL || !play(&theme, bytes, size, "Link's theme")) {
        sub_000F0360();
        return;
    }
    recomp_runtime.registers.esp += 4u;   /* (the original's ret) */
}

/* 0xF05A0(track): plays a track */
static void track_start(void)
{
    const uint32_t esp = recomp_runtime.registers.esp;
    uint32_t size = 0u;
    const uint8_t *bytes = NULL;
    if (*recomp_memory_u32(esp) == WINNER_RETURN && *recomp_memory_u32(esp + 4u) == WINNER_MUSIC && sc2_guest_loaded(LINK)) {
        const uint32_t record = *recomp_memory_u32(WINNER);
        if (record != 0u && *(const int16_t *)(const void *)recomp_memory(record + 0x58u, 2u) == (int16_t)LINK)
            bytes = sc2_guest_link_win(&size);
    }
    if (bytes != NULL) call_guest(0xEE400u, NULL, 0u);
    if (bytes == NULL || !play(&win, bytes, size, "Link's victory")) {
        sub_000F05A0();
        return;
    }
    recomp_runtime.registers.esp += 4u;   /* (the original's ret) */
}

RecompFunction sc2_guest_music_lookup(uint32_t address)
{
    switch (address) {
    case 0x000f0360u: return music_start;
    case 0x000f05a0u: return track_start;
    default: return NULL;
    }
}
