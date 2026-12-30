<p align="center">
  <img src="switch/assets/icon.jpg" alt="Soulcalibur II NX" width="280" />
</p>

# Soulcalibur II NX for Nintendo Switch

[![Platform: Nintendo Switch](https://img.shields.io/badge/Platform-Nintendo%20Switch-E60012.svg?logo=nintendoswitch&logoColor=white)](https://github.com/Tac24/soulcalibur2-nx/tree/all-fixes)
[![Version: 0.7.10](https://img.shields.io/badge/Version-0.7.10-purple.svg)](CHANGELOG.md)
[![Performance: 60 FPS](https://img.shields.io/badge/Performance-60%20FPS-brightgreen.svg)]()
[![Resolution: 1080p Docked / 720p Handheld](https://img.shields.io/badge/Resolution-1080p%20%7C%20720p-blue.svg)]()
[![Original port: markaurel13](https://img.shields.io/badge/Original%20port-markaurel13-orange.svg)](https://github.com/markaurel13/soulcalibur2-nx)
[![This version: Tac24](https://img.shields.io/badge/This%20version-Tac24-orange.svg)](https://github.com/Tac24/soulcalibur2-nx)

> **This is Tac24's version (0.7.10)** of [markaurel13's Soulcalibur II NX](https://github.com/markaurel13/soulcalibur2-nx), with fixes for the picture, the sound, the movies and the guest fighters, and GameCube-style buttons. It is separate from the original: please report problems with this version here, not there.

A high-performance native port of **Soulcalibur II** (Xbox NTSC-U) for the Nintendo Switch, built via static recompilation.

Unlike traditional emulation, the original game runs natively on Nintendo Switch hardware with zero emulation overhead—delivering full-speed **60 FPS** gameplay, sharp **1080p** visuals on TV, and **all console-exclusive guest fighters (Spawn, Link, and Heihachi)** playable together.

---

## 🆕 What's New in This Version

**Picture**
- Fights fill the whole screen, with no bars at the top or bottom, and fighters are no longer drawn too wide.
- Menus keep their proper shape instead of being stretched. *(Mod Menu: **Picture Shape** and **Fill Screen**)*
- The quick fades to and from black work.

**Movies and sound**
- Movies play smoothly, and the opening movie is back. Press **A**, **B** or **+** to skip it, or turn it off in the Mod Menu.
- The whole game is louder, most of all the menus, music and movies.

**Link and Heihachi**
- Link's bow, bombs and boomerang only show while he uses them.
- Their own scenes before the final Arcade fights, in place of Spawn's.
- Their own records and rankings, cameras and voice lists in Character Profiles.
- Link's Legend of Zelda theme and victory tune, from your GameCube disc.

**Controls**
- A **GameCube** button layout (see [Controls](#-controls)).
- Holding **Minus (-)** for a second opens the Mod Menu, with all the options.

The full list is in the [changelog](CHANGELOG.md).

> [!NOTE]
> Some of this has been built but not yet confirmed on a Switch: the GameCube layout, the louder sound, and the guests' final-fight scenes, records and Character Profiles.

---

## ✨ Features

- **All Console-Exclusive Fighters Included:** Play with **Spawn** (Xbox), **Link** (GameCube), and **Heihachi** (PS2) all in one definitive roster.
- **Full-Speed 60 FPS on Stock Clocks:** Plays smoothly at 60 FPS in both Handheld and Docked modes with zero overclocking required.
- **16:9 Native Widescreen:** True panoramic 16:9 gameplay with an expanded field of view and ZERO character stretching—filling both the Switch screen and your TV edge-to-edge on Full HD
- **Faithful Xbox Visuals:** Dynamic lighting, real-time shadows, stage effects, and character models rendered natively on Switch hardware at Full HD.
- **Original Audio & Full FMV Cutscenes:** Crisp stereo sound, character voices, background music, and full video cinematics (`movie.afs` & `bgm.afs`).
- **2-Player Local Battles:** Challenge friends in VS mode using Handheld, Gamepad, or Joy-Cons.
- **All Classic Modes Included:** Arcade, VS Battle, Team Battle, Time Attack, Survival, Practice, and Weapon Master, with automatic saving to your microSD card.

---

## 📁 Installation (Nintendo Switch)

1. **Prepare Game Assets (Web Installer):**
   - Open the **[Soulcalibur II NX Web Installer](https://tac24.github.io/soulcalibur2-nx/)** in your browser (runs 100% locally—no Python, Java, or extra tools required).
   - Drop your own legal **USA (NTSC-U)** copies of all three discs:
     - **Xbox** (`.iso` / `.xiso`) — Base game + Spawn
     - **GameCube** (`.iso` / `.gcm` / `.ciso` / `.nkit.iso`) — Extracts Link
     - **PlayStation 2** (`.iso`) — Extracts Heihachi
   - *(Optional)* Drop a compatible Dolphin **HD Textures Pack** archive (`.7z` / `.zip` / `.rar`) — unused textures are skipped and combined textures are converted automatically into `switch/soulcalibur2/textures/`.
   - Click **Build Switch Package** to generate `soulcalibur2_nx_package.zip` and extract it to the root of your Nintendo Switch microSD card (`sdmc:/`). *(In browsers without direct disk saving like Brave/Firefox, if HD Textures push the package over 1.85 GB, it will download `soulcalibur2_nx_package.zip` + `soulcalibur2_nx_textures.zip` separately — extract both to `sdmc:/`.)*

2. **Make `soulcalibur2.nro` with the easy builder:**
   - It is made on your computer from **your own** `Default.xbe`, because the program contains the game's code and can't be shared ready-made. You don't need to know how to program.
   - Install [Docker Desktop](https://www.docker.com/products/docker-desktop/) (free for personal use) and start it.
   - Make a new folder. Put your `Default.xbe` in it: it is in the package from step 1, in `switch/soulcalibur2/`.
   - Save the builder in the same folder: **[Build-Windows.bat](https://github.com/Tac24/soulcalibur2-nx/raw/all-fixes/tools/easy-build/Build-Windows.bat)** for Windows, or **[build-mac-linux.sh](https://github.com/Tac24/soulcalibur2-nx/raw/all-fixes/tools/easy-build/build-mac-linux.sh)** for Mac and Linux. *(If the browser shows the text instead, right-click the link and choose **Save link as**.)*
   - **Windows:** double-click `Build-Windows.bat`. **Mac and Linux:** open a terminal in the folder and run `sh build-mac-linux.sh`.
   - Wait 20 minutes to an hour. `soulcalibur2.nro` appears in the folder. A Mac with an Apple chip takes longer.
   - Copy `soulcalibur2.nro` into `sdmc:/switch/soulcalibur2/`.

Your microSD card directory structure should look like this:

```text
sdmc:/
└── switch/
    └── soulcalibur2/
        ├── soulcalibur2.nro        # The program (from the easy builder)
        ├── Default.xbe             # Original Xbox executable
        ├── guests.olk              # Combined game assets + Link & Heihachi (from Web Installer)
        ├── movie.afs               # FMV cutscenes
        ├── bgm.afs                 # Background music
        └── textures/               # Optional converted HD textures (from Web Installer)
```

> [!IMPORTANT]
> **Updating from another version:** back up your save, then replace `soulcalibur2.nro`, and rebuild `guests.olk` with **this version's** [Web Installer](https://tac24.github.io/soulcalibur2-nx/) (the original's can't make the new file). It holds Link's and Heihachi's own scenes, cameras and voice lists, and Link's music. With an old one the game still runs, without them.

> [!TIP]
> Launch **Soulcalibur II NX** from the Homebrew Menu using **title override** (hold `R` while launching a game) for full RAM access.

---

## 🎮 Controls

The face buttons follow **Button Layout** in the Mod Menu (hold **Minus** for a second). **GameCube** is the default for a new setup; if you have played before, choose it once.

| Button | GameCube | Xbox |
| :--- | :--- | :--- |
| **`A`** in fights | Horizontal Attack (`A`) | Kick (`K`) |
| **`B`** in fights | Guard (`G`) | Guard (`G`) |
| **`X`** in fights | Kick (`K`) | Vertical Attack (`B`) |
| **`Y`** in fights | Vertical Attack (`B`) | Horizontal Attack (`A`) |
| Confirm in menus | **`A`** | **`B`** |
| Go back in menus | **`B`** | **`A`** |
| Change costume on character select | **`X`** | **`X`** (the screen says Y) |
| Other prompts on the screen | The button with that letter | By place: **`X`** for Y, **`Y`** for X |

These are the game's controller type A. The game's own controller settings show them with the letters to press in the GameCube layout, and you can change them there.

The rest is the same in every layout:

| Switch Input | Xbox Equivalent | In-Game Action (Default) |
| :--- | :--- | :--- |
| **Left Stick / D-Pad** | Left Stick / D-Pad | Movement (8-Way Run) / Menu Navigation |
| **`L`** | `Black` | `A + B` |
| **`R`** | `White` | Kick (`K`) |
| **`ZL`** | `LT` (Left Trigger) | Guard (`G`) |
| **`ZR`** | `RT` (Right Trigger) | `A + B + K` (Soul Charge) |
| **`Plus (+)`** | `Start` | Start / Pause Menu |
| **`Minus (-)`** | — | **Hold (1s) to open the Mod Menu** |
| **`L3` / `R3`** *(Stick Clicks)* | `L-Thumb` / `R-Thumb` | Custom / Macro Bindings |
| **`L` + `R` + D-Pad Down** | — | Show or hide the FPS counter |

---

## 🛠️ Building from Source

This is for changing the code. To play, use the [easy builder](#-installation-nintendo-switch) above.

### Prerequisites
- [devkitPro](https://devkitpro.org/) with `devkitA64`, `libnx`, `deko3d`, `uam`, `cmake`, and `ninja`
- Python 3 (for lifting the Xbox executable)

### 1. Get the source
```bash
git clone --recursive -b all-fixes https://github.com/Tac24/soulcalibur2-nx.git
cd soulcalibur2-nx
```

### 2. Lift the game's executable
Put your own `Default.xbe` (USA) in `private/disc/`. It is the only game file the build needs. Lifting takes several minutes.

```bash
mkdir -p private/program/disasm private/program/generated private/program/metadata
python3 -m venv private/venv
private/venv/bin/pip install capstone
python3 tools/build_game.py lift
```

### 3. Build `soulcalibur2.nro`
```bash
python3 -c "import sys; sys.path.insert(0, 'tools'); import build_game; build_game.merge()"
cmake -S switch -B build/switch -DCMAKE_TOOLCHAIN_FILE=/opt/devkitpro/cmake/Switch.cmake -DCMAKE_BUILD_TYPE=Release -G Ninja
cmake --build build/switch --target soulcalibur2_nro
```

After changing which of the game's functions are replaced, delete `private/program/runtime-sources` and `build/switch` and run step 3 again.

The compiled executable will be generated at `build/switch/soulcalibur2.nro`.

---

## 🙏 Credits & Upstream

- **Original Nintendo Switch Port:** [markaurel13/soulcalibur2-nx](https://github.com/markaurel13/soulcalibur2-nx)
- **Upstream Recompilation Project:** [tmcleroy/soulcalibur2-recomp](https://github.com/tmcleroy/soulcalibur2-recomp), which many of the fixes here come from
- **This Version:** [Tac24](https://github.com/Tac24), with the help of Claude Code
- **Switch Graphics & SDK:** [fincs/deko3d](https://github.com/fincs/deko3d) & [devkitPro / libnx](https://github.com/switchbrew/libnx)

---

## ⚖️ Legal Notice

This repository contains **no copyrighted game assets, ROMs, XBEs, or binary data**. You must supply your own legally obtained copy of **Soulcalibur II (Xbox NTSC-U)** to run or build this project.
