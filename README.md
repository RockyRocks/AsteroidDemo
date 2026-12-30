# AsteroidDemo

A classic **C++ / OpenGL / Win32** Asteroids-style arcade game demo built as a modular game-engine project (`common/`, `engine/`, and `game/`).

## Overview

AsteroidDemo supports 1-player and 2-player local gameplay across up to **10 rounds × 6 levels**, featuring:

- Custom state manager (`SetupState`, `TitleScreenState`, `MainGameState`, `OptionState`, `ScoreState`, exit confirmation states)
- Vector-rendered ships, asteroids, bullets, lasers, explosions, and bitmap-free vector stroke UI font (`engine/ui/`)
- Enemy AI powered by a finite state machine (`SeekAsteroid`, `FetchAsteroid`, `AttackPlayer`)
- DirectInput keyboard/gamepad input layer (`engine/input/PCInputcontroller.*`)
- OpenAL/ALUT audio subsystem (`engine/sound/`)
- 2D collision detection (circle–circle and finite circle–line segment tests in `game/physics/`)

## Repository Layout

```text
AsteroidDemo/
├── Asteroid Demo_RRK.sln                 # Visual Studio solution
├── Asteroid Demo_RRK/
│   ├── Asteroid Demo_RRK.vcxproj         # MSVC project file
│   ├── main.cpp                          # Entry point & GLUT loop
│   ├── common/                           # Logger, StateManager, WinTimer, MathLib, Bitmap, Random, SmartPtr, Utils
│   ├── engine/                           # Engine loop, OpenGL gfx, DirectInput, OpenAL sound, AI FSM, vector UI
│   ├── game/                             # Game constants, entities, collision physics, game states
│   └── 3rdParty/                         # Bundled GXBase/GLUT/OpenAL headers and glut32.dll
├── LICENSE                               # MIT License
└── README.md
```

## Controls

### Default Keyboard Bindings

| Action | Player 1 | Player 2 |
| --- | --- | --- |
| Thrust / Move Forward | `Up Arrow` | `W` |
| Turn Left | `Left Arrow` | `A` |
| Turn Right | `Right Arrow` | `D` |
| Fire | `Right Ctrl` | `Left Ctrl` |

### Menus & Global Keys

- **Title Screen:** `Left` / `Right` Arrow = 1 or 2 players, `Up` / `Down` Arrow = Normal / Hard difficulty, `Enter` = Start, `Tab` = Options, `Space` = High Scores, `Esc` = Exit prompt
- **In-Game:** `Esc` = Exit to Title prompt *(Debug builds only: `Y` = next level, `N` = previous level)*
- **Exit Prompts:** `Y` = Confirm, `N` = Cancel
- **Options Screen:** `F1`–`F5` toggle display labels, `Esc` = Return to Title
- **Score Screen:** `Esc` or `Space` = Return to Title

Optional gamepad axes/buttons can be mapped through `Input.cfg`.

## Dependencies & Building

This is a **Windows-only** Visual Studio / MSVC project targeting Win32:

- **Compiler / IDE:** Visual Studio (solution format 12.00 / VS 2012; `.vcxproj` currently specifies toolset `v100`)
- **Graphics:** OpenGL, GLUT (`3rdParty/gxbase/glut32.dll`), and GXBase
- **Audio:** OpenAL & ALUT (headers bundled under `3rdParty/OpengLLibrary/Sound/include/`)
- **Input:** DirectInput 8 (DirectX SDK June 2010)
- **Windows SDK:** `v7.1` (for legacy paths referenced in `.vcxproj`)

### Missing External Files (Required to Build & Run)

The repository does not currently include:

1. **Third-party `.lib` binaries** under `Asteroid Demo_RRK/3rdParty/gxbase/lib/`, `3rdParty/OpengLLibrary/lib/`, and `3rdParty/OpengLLibrary/Sound/lib/` (`OpenAL32.lib`, `alut.lib`, `gxbase*.lib`, etc.).
2. **Runtime assets (`Bin/`)**: `Config.cfg`, `Input.cfg`, `ScoreBoard.Rocky`, `data/Asteroid.txt`, `data/enemy1.txt`–`enemy6.txt`, `data/player1.txt`, `data/player2.txt`, `resources/images/backdrop.bmp`, and audio files (`data/music.wav`, `data/bg1.wav`–`bg6.wav`, `data/efire.wav`, `data/explosn.wav`).

Also note for Debug builds: `3rdParty/gxbase/lib/readme.txt` requires the Debug Multithreaded DLL CRT (`/MDd`).

### Build Steps (Once Dependencies & Assets Are Restored)

1. Restore the missing `.lib` files and update include/library paths in `Asteroid Demo_RRK/Asteroid Demo_RRK.vcxproj` if your SDK locations differ.
2. Open `Asteroid Demo_RRK.sln` in Visual Studio.
3. Select **Win32** and **Release** (or **Debug** after switching Runtime Library to `/MDd`), then build.
4. Ensure `glut32.dll`, `OpenAL32.dll`, `alut.dll`, and the `Bin/` data/config/resource files are placed in the working directory next to the executable.

## Known Limitations

- **Options screen toggles** (`F1`–`F5`) only update UI labels; `F6`–`F9`, `"F1 - F4 ALSO AVAILABLE DURING GAME"`, and `/WINDOW` CLI flag are unimplemented stubs.
- **Difficulty selector** on the title screen is logged but does not yet alter gameplay balance or AI difficulty.
- **High-score persistence:** `ScoreState` reads `ScoreBoard.Rocky` if present, but does not write updated high scores back to disk.
- **Uncompiled prototype:** `engine/ai/Boid.h` / `Boid.cpp` are excluded from the `.vcxproj` and contain unfinished DirectX 9 prototype code.

## Recent Code Review & Fixes

A comprehensive C++ and 3D graphics audit was performed and tracked via GitHub Issues:

- **#1** Math library, `Matrix44f`, UV ordering, matrix-stack, viewport, texture-cache, and explosion fixes
- **#2** Collision primitives/detector, physics drag, enemy heading/cooldown, laser update order, AI FSM, and ownership-leak fixes
- **#3** Memory leaks, buffer overflows (`bKeyBuffer[34]`, `LoadCfgInfo`), `WinTimer` 10× delta-time scaling, `Bitmap` parser fixes, `PCSound`/`SoundUtil` OpenAL cleanup, `GUI` safety, and shutdown ordering
- **#4** `MainGameState` round bounds, asteroid spawning, `GetOwner`/`GetOwning` crash fix, `TitleScreenState` input re-entry, `EntityManager::removeEntity`, and `ScoreState` parsing fixes
- **#5** Header/portability fixes (include paths, casing, missing standard headers, include guards, non-standard enums)

## Repository Workflow

- **Automatic branch deletion:** GitHub repository setting `delete_branch_on_merge` is enabled so feature branches are automatically deleted after a pull request is merged.

## Credits & Third-Party Notices

- Originally authored by **RockyRocks** (module assignment demo, 2018).
- Utility origins noted in source comments: NeHe-based `WinTimer`, GameDev.net-inspired `Bitmap`, zlib Adler-32-based `HashedString`, and Knuth/MT19937 `Random`.

## License

This project is licensed under the [MIT License](LICENSE).
