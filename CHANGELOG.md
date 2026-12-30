# Changelog

## 0.8.0 (Switch, Tac24's fork)

- **The easy builder** (tools/easy-build): `soulcalibur2.nro` made from your own `Default.xbe` with one file to start, on
  Windows, Mac or Linux.
- **Character select**: `guests.olk` is kept open between fighters and costumes. Opening it again for each took 40 to 130 ms
  of the SD card's time, the stutter when changing them.
- **"X: Change Costume"** again: 0.7.9's prompt still showed Y, which the game has a second number for.
- **Sound**: short sounds (the menus' above all) no longer break up or lose their ends. A voice keeps two frames' worth
  in hand rather than one or less, plays out what it has when the game is done with it, and loud sounds are no longer
  smoothed at every frame.

## 0.7.9 (Switch, Tac24's fork)

- **"X: Change Costume"**: the character select's prompt names X in the GameCube layout, as X does it.
- **Costumes** past the first are no longer loaded ahead, which made changing them slower.

## 0.7.8 (Switch, Tac24's fork)

- **Character select**: 0.7.5 held HD textures to a few a frame, which made changing a fighter or costume slower. That is
  undone, and the other costumes load ahead only while the game itself loads nothing.
- **GameCube layout**: X changes the costume on the character select (its prompt still names the Xbox's Y).

## 0.7.7 (Switch, Tac24's fork)

- **The controller settings show the GameCube layout as it is**: they listed the Xbox's buttons (A guard, X horizontal).
  Types A, B and C are now the game's own with the GameCube's buttons, and a set of your own does what it shows.

## 0.7.6 (Switch, Tac24's fork)

- **GameCube layout**: X and Y in menus do what the prompts on the screen say ("Y change costume"); they were swapped.

## 0.7.5 (Switch, Tac24's fork)

- **Character select is smoother when a costume changes**: only each fighter's first was loaded ahead; the others are now
  too, with title override. HD textures of a new fighter come in over a few frames, not all in one.
- **Button Layout** has GameCube and Xbox only. Nintendo, a mix of the two, is gone: it becomes GameCube.

## 0.7.4 (Switch, Tac24's fork)

- **GameCube buttons** (Mod Menu, Button Layout): A horizontal, B guard, X kick and Y vertical in fights, and A to confirm
  in menus. The default for a new setup; choose it once if you had another.
- **The Exhibition Theater** and the Museum's other viewers take a menu's buttons, A to confirm, but in the Xbox layout.
- **Link's and Heihachi's Character Profiles**: the viewer showed them with Spawn's camera (Link too low in the picture)
  and listed Spawn's voice lines. They have their own, from the GameCube and PS2 discs: build `guests.olk` again.
- **Link's victory tune** from your GameCube disc plays when he wins, in place of the usual one: build `guests.olk` again.

## 0.7.3 (Switch, Tac24's fork)

- **The whole game is louder**, most of all the menus, music and speech, which were kept as low as the busiest fights.

## 0.7.2 (Switch, Tac24's fork)

- **Movies are louder**: they were kept as low as fights are, which need room for many sounds at once.

## 0.7.1 (Switch, Tac24's fork)

- **Movies play smoothly** (Switch): a new frame was taken for the last one, and not shown, when the left edge of the
  picture hadn't changed.
- **The opening movie is back** (Switch): it had been left out. A, B or + skips it and the logos, and **Opening Movie** in
  the Mod Menu turns it off.

## 0.7.0 (Switch, Tac24's fork)

- **Link's bow, arrow, bomb and boomerang** showed when he wasn't using them: under his feet in a jump, and for a moment
  between two moves. They are now hidden until he takes them out, as on the GameCube, in replays too.
- **Link's and Heihachi's own scenes before Arcade's last fights**, from the GameCube and PS2 discs, in place of Spawn's.
  Build the guests' file (`guests.olk`) again after updating; with an older one Spawn's still play.
- **The quick fades to and from black** (Switch): the game does them with the Xbox's gamma ramp, which the Switch's
  picture left out, so screens cut from one to the next. They fade now, while the game loads too.
- **Link and Heihachi in the Records**: they have play counts, win ratios and rows in the modes' rankings of their own,
  where their plays counted as Spawn's and their results were not taken. A save made before loads as it was.
- **Link's theme**: The Legend of Zelda's music plays where the GameCube plays it: Arcade's destined battle against him,
  his profile, the Exhibition Theater, and fights with him in several modes when the stage's own music is the first.
  It comes from your GameCube disc: build `guests.olk` again.
- **Fighters' shadows stay dark**: they went faint or flickered when a frame ran past the Xbox's budget.
- **The opening movie and the others take less of the processor**: the busy parts of their decoder are done natively.
- **The menus' fades out no longer take twice as long** as on the Xbox.
- **Sounds the game stops with a fade** fade out in place of cutting off.
- **Link and Heihachi**: Inferno fights them with Nightmare's moves; the camera pans away after him, as on their
  consoles; they are met as opponents in Extra Arcade, Weapon Master and the computer's teams in Team Battle, Heihachi in
  Extra Time Attack; the results of Survival count them; they have a loading picture; reopening Weapon Master's
  character select as Link in his fourth outfit no longer stops the game.
- **Their weapon unlocks, Weapon Gallery and Weapon Master's select work everywhere** (Switch): the build made the game's
  direct calls go past the port's own versions of 16 functions.
- **Lizardman, Assassin and Berserker** have their own scenes at the end of Arcade, and show locked in the Museum's
  Character Profiles and Character Ending, which have nothing of theirs.
- **Character select**: the fifth column's cards slide off as the grid closes; none is left spinning on the stage select.
- **Records' play time** counts.
- **Fill Screen** (Switch, Mod Menu, on by default): the black bars at the top and bottom of the picture are gone, and it
  fills the screen's height as on the GameCube and PS2. Off, the picture is as the Xbox shows it.
- **Widescreen fights in their right shape**: the game's own 16:9 mode drew them about 6% too wide.
- **Picture Shape** (Switch, Mod Menu): **16:9 Fights** (the default) shows the fights 16:9 with their life bars and text in
  the right shape, and the menus, select screens and movies 4:3, black at the sides, where they were a third too wide.
  **Stretched** has the menus fill the width as before; **4:3** shows the whole game as on a 4:3 television.
- **After a match, the next screen's background no longer shows** while the game loads: the last frame stays.

## 0.4.0-beta.1

The bonus fighters unlock as on the Xbox, the menus' lettering in HD from the texture pack, weapon swing sounds, and
fixes for stuttering and repeating sound. Both players need this version to play each other online.

- **Assassin, Berserker and Lizardman** ([#47](https://github.com/tmcleroy/soulcalibur2-recomp/issues/47)): once
  unlocked (in Weapon Master), they can be picked in every mode, and their Arcade plays to the end. The character
  select screen's small portraits no longer show a seam and a doubled step beside Random in widescreen.
- **Sound stuttering** ([#54](https://github.com/tmcleroy/soulcalibur2-recomp/issues/54)): sound could stick on one
  short piece and repeat it for several seconds (most often after a pause, in busy fights). It plays on now.
- **HD menu lettering** ([#56](https://github.com/tmcleroy/soulcalibur2-recomp/issues/56)): the HD texture pack
  import now covers the menus' lettering (the titles, choices and help lines on every screen), in all 16 of its
  colours: 9 from the pack, the rest made from the pack's grey lettering in the game's own colours, read from your
  Xbox disc. Import the pack again on the Textures page to get it.
- **Weapon swing sounds**: the whoosh of a swing is heard again. Its pitch moves every frame, and each change started
  the sound over on silence, so it never played (on every system).
- **Music repeating a phrase** ([#32](https://github.com/tmcleroy/soulcalibur2-recomp/issues/32),
  [#34](https://github.com/tmcleroy/soulcalibur2-recomp/issues/34)): when the game was held up for a moment (the
  Steam overlay opening, a slow card, the system taking a while to hand back the window's picture), the music went on
  from part of the track it had already played and repeated it. Now the music waits and goes on from where it was.
- **Link's hair**: the locks framing his face are drawn again, fixing the dark gaps near his temples in character select and fights. The guests' file is rebuilt once.

## 0.3.0-beta.1

The GameCube HD texture pack, the European disc in its five languages on the Mac, and fixes: Linux starts without
shaderc installed, Heihachi's hair, and a Museum freeze. Both players need this version to play each other online.

- **HD textures** ([#11](https://github.com/tmcleroy/soulcalibur2-recomp/issues/11)): the GameCube version's HD
  texture pack for Dolphin (*Soulcalibur 2 Complete HD Textures*), imported from your own download on the launcher's
  new Textures page and matched to the Xbox's textures (about 4,300 of them: characters, Link included, stages,
  menus), drawn while **HD textures** is on (it also switches in the in-game menu, while playing). **Dump textures**
  writes each texture the game draws to a folder, for making your own pack.
- **The European disc** ([#17](https://github.com/tmcleroy/soulcalibur2-recomp/issues/17)): the launcher also takes
  the PAL (Europe, Australia) disc, which plays in English, German, French, Spanish or Italian (the **Language**
  feature). For now on the Mac only, and without the guests.
- **Linux: the game starts without shaderc installed** ([#40](https://github.com/tmcleroy/soulcalibur2-recomp/issues/40)):
  on a system without the shaderc library (Debian and Ubuntu without `libshaderc1`, Arch without `shaderc`) the
  game stopped at once with "code 2". The Linux folder now carries its own `libshaderc_shared.so.1`.
- **Heihachi's hair**: his white hair no longer shows teal and yellow highlights (the PlayStation 2 disc's material
  colours were read from the wrong place). The launcher asks to rebuild the guests' file once. Thanks to Unitghit
  ([#24](https://github.com/tmcleroy/soulcalibur2-recomp/pull/24)).
- **No more freeze in the Museum on a new save**: with the guest characters loaded, Mode Select showed Museum
  before anything in it was unlocked, and pressing Down in its empty menu froze the game. The Museum now shows once
  something in it is unlocked, as on the Xbox.

## 0.2.2-beta.1

A fix for the game closing with "The game stopped with code 2" as a fight loads, and clearer messages when the game
stops: what happened, in plain words, which log to send and where. Both players need this version to play each
other online.

- **No more "code 2" as a fight loads** ([#20](https://github.com/tmcleroy/soulcalibur2-recomp/issues/20),
  [#22](https://github.com/tmcleroy/soulcalibur2-recomp/issues/22)): the game closed itself when a sound reached a
  piece of data it couldn't decode (seen before Inferno in Arcade and in Weapon Master). That piece now plays as
  silence, as on the Xbox, and the game goes on.
- **When the game stops, the launcher says why and what to do**: what the code means in plain words (a part of the
  game this version can't handle yet, or a crash), the log of that run kept as `logs/stopped-<date-time>.log` (the
  game's log is written over at every start), **Show the log**, and **Report on GitHub**, which opens a new issue
  with its title filled in. Started straight from a Steam shortcut, the game shows the same in a box.

## 0.2.1-beta.1

Online play on Windows works: hosting no longer closes the game when the other player comes. Both players need
this version to play each other online.

- **Online on Windows**: hosting closed the game when the other player came, and no match began. The host's game
  starts over for the match, and on Windows the new copy was given its arguments without quotes, so a path with a
  space in it (the game's own save folder has one) came apart and the copy never started. It now starts with each
  argument quoted, and waits a moment for the copy before it to let go of the save.

## 0.2.0-beta.1

Soulcalibur II on Android phones and tablets, sharper pictures for 4K screens (up to 8x the Xbox's resolution),
steadier frames on 120 Hz Macs, an FPS counter, the character select laid out around the guests, and *Unlock
everything* now kept in your save. Both players need this version to play each other online.

- **Unlock everything is kept** ([#5](https://github.com/tmcleroy/soulcalibur2-recomp/issues/5)): the cheat
  unlocked everything only until the game was closed. The game saves its unlocks from a packed copy, which the
  cheat left as it was; it now updates that too, so the next save keeps everything.
- **Resolutions up to 8x**: 5x (3200x2400), 6x (3840x2880) and 8x (5120x3840) on the Graphics page, for 4K
  screens and fast graphics cards.

  ![Link and Heihachi at 8x (5120x3840), a part of the picture at full size](https://raw.githubusercontent.com/tmcleroy/soulcalibur2-recomp/v0.2.0-beta.1/docs/screenshots/resolution-8x.jpg)
- **Steadier on 120 Hz screens (Mac)**: the game's 60 frames a second now follow the display's refreshes, so on a
  120 Hz (or 60, 180, 240 Hz) screen each frame stays up for the same number of refreshes. Before, about one frame in
  thirty was shown for one refresh and the next for three, a small hitch every second or two.
- **FPS counter**: frames shown each second in the top right corner, on the Graphics page and in the in-game menu
  (off at first).

  ![The FPS counter in the top right corner of a fight](https://raw.githubusercontent.com/tmcleroy/soulcalibur2-recomp/v0.2.0-beta.1/docs/screenshots/fps-counter.jpg)
- **Android**: the launcher and the game in one app (`Soulcalibur2Recomp-android.apk`, 64-bit, Android 10 or later),
  with touch controls that are player 1's pad and work the in-game menu; Android's Back opens the menu. The discs
  you choose are copied into the app's folder.

  ![Soulcalibur II on Android with the touch controls](https://raw.githubusercontent.com/tmcleroy/soulcalibur2-recomp/v0.2.0-beta.1/docs/screenshots/android-touch.jpg)
- **Character select centred with the guests**: the grid, which the guests' fifth column made half a column
  wider on the right, is centred again, clear of player 2's model.
- **Character select in rows of five** ([#6](https://github.com/tmcleroy/soulcalibur2-recomp/issues/6)): with the
  guests, the 25 characters fill five rows of five, Link and Heihachi beside Spawn, and Random sits alone under the
  middle column. Down from the bottom of any column, or Up from the top row, goes to Random.

  ![Link and Heihachi on VS Battle's character select, the grid in rows of five](https://raw.githubusercontent.com/tmcleroy/soulcalibur2-recomp/v0.2.0-beta.1/docs/screenshots/select-link-heihachi.jpg)

## 0.1.0-beta.2

The first public release. Online play is smoother and easier to start: fights run at full speed on a Steam Deck, a host keeps playing while waiting for someone to join, and joining explains itself when the two players' guests differ. Also new: RetroArch's CRT and scanline shaders. Both players need this version to play each other online, and guests built by beta.1 should be rebuilt (the launcher's Guest page asks).

- **Licenses in every download**: each archive carries `THIRD_PARTY_NOTICES.md` and the third parties' license texts.
- **Online: a host plays while waiting**: hosting (from the launcher or the menu) no longer takes the controls away
  until someone joins; the game starts over for the match when they do.
- **Online: guests that differ are named**: joining a match whose guest characters were built differently (or on one
  machine only) says so, instead of "different builds".
- **Online: full speed in fights**: a fight saved the whole game's memory every frame for rollback, which held a Steam
  Deck (and its opponent) to about 48 frames a second; it is now saved only on frames played on a guess of the other
  player's controls.
- **Online: T opens the chat again**: the key was taken as already held before it was looked at.
- **Guests: a version stamp**: the guests' file records which release's converter built it, and the Guest page asks
  for a Rebuild when it is from an earlier one (online play needs both players' guests from the same).
- **Shaders**: RetroArch's CRT, scanline and edge-smoothing shaders (CRT Royale, CRT Guest, CRT Lottes and more),
  or your own preset, on the Graphics page and in the in-game menu.
- **Run-ahead removed**: it cost too much speed, even on fast machines. A `run_ahead` line left in `settings.ini`
  does nothing.

## 0.1.0-beta.1

The first release: Soulcalibur II (Xbox) as a native program for macOS and Linux (Steam Deck and Steam Machine
included), with the GameCube's and PlayStation 2's guests beside Spawn, a training mode, online play with
rollback, a free camera and widescreen.

- **Guests**: Link (from your GameCube disc) and Heihachi (from your PlayStation 2 disc), converted on your machine,
  stand beside Spawn on the select screens, in Arcade (to their own endings), VS, the Extra modes, Weapon Master and
  the Museum, with their profiles unlocked by clearing Arcade.
- **Training**: hit boxes, frame data with a frame meter, an input display, a combo readout, start over, a dummy
  that records and replays, health refill and infinite time; save states, pause, frame advance and speeds from 1/8
  to 8x.
- **Online play**: host from the launcher or the in-game menu, join with a code, from the lobby or by invitation
  from the launcher's waiting room; rollback in fights, the players' names, ping, chat (T), win streaks, and
  reconnecting after a drop.
- **Run-ahead** (1 or 2 frames): fights shown sooner after a press.
- **Free camera and photo mode**: fly the camera in fights and menus, pause and step the fight, hide the HUD (the
  picture then fills the screen) and take screenshots.
- **Widescreen** (the game's own 16:9) and resolutions up to 4x; an endless CPU battle; cheats; an in-game menu; a
  launcher that checks your disc, builds the guests, sets features and controls, and updates itself.
