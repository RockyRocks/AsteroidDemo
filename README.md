# AsteroidDemo

A C++ / OpenGL / Win32 Asteroids-style arcade demo with 1-player and 2-player local gameplay across 10 rounds × 6 levels, vector-rendered graphics/UI, and FSM-driven enemy AI.

## Controls

| Action | Player 1 | Player 2 |
| --- | --- | --- |
| Thrust | `Up Arrow` | `W` |
| Turn Left | `Left Arrow` | `A` |
| Turn Right | `Right Arrow` | `D` |
| Fire | `Right Ctrl` | `Left Ctrl` |

- **Menus:** `Left`/`Right` = players, `Up`/`Down` = difficulty, `Enter` = start, `Tab` = options, `Space` = high scores, `Esc` = exit/back (`Space` also returns from high scores)
- **Exit Prompts:** `Y` = confirm, `N` = cancel
- **Debug Builds (In-Game):** `Y` = next level, `N` = previous level
- **Gamepad:** Optional mapping via `Input.cfg`

## Libraries & Dependencies

- **Platform / Toolchain:** Windows (Win32), Visual Studio (`Asteroid Demo_RRK.sln` VS 2012 format; `.vcxproj` uses `v100` toolset)
- **Graphics:** OpenGL, GLUT (`3rdParty/gxbase/glut32.dll`), GXBase (headers in `3rdParty/gxbase/inc/`)
- **Audio:** OpenAL & ALUT (headers in `3rdParty/OpengLLibrary/Sound/include/`)
- **Input:** DirectInput 8 (`dinput8.lib`, `dxguid.lib`)
- **Linked SDKs in `.vcxproj`:** Windows SDK `v7.1`, DirectX SDK (June 2010) (`d3d10.lib`, `d3dx10.lib`), `OpenAL32.lib`, `alut.lib`
- **CRT Note:** Debug builds require `/MDd` (`MultiThreadedDebugDLL`) for GXBase

## Limitations

- **Windows-only:** Depends on Win32, DirectInput 8, GLUT, and legacy MSVC/SDK paths.
- **Missing files to build/run:** External `.lib` binaries (`3rdParty/gxbase/lib/`, `3rdParty/OpengLLibrary/lib/`, `3rdParty/OpengLLibrary/Sound/lib/`) and runtime `Bin/` assets (`Config.cfg`, `Input.cfg`, `ScoreBoard.Rocky`, `data/*.txt`, `data/*.wav`, `resources/images/backdrop.bmp`) are not in the repo.
- **Unimplemented UI features:** Options screen toggles (`F1`–`F5`) only change labels; `F6`–`F9`, in-game `F1`–`F4`, and `/WINDOW` flag are stubs.
- **Difficulty selector:** Logged at game start but does not yet alter gameplay or AI.
- **High scores:** `ScoreBoard.Rocky` is read if present, but updated scores are not saved back to disk.
- **Dead prototype:** `engine/ai/Boid.h` and `Boid.cpp` are excluded from the build and contain unfinished DirectX 9 code.

## License

[MIT](LICENSE)
