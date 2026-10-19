# 3D Interactive Rubik's Cube Game (C + raylib)

Turn the cube yourself, scramble it, or press **ENTER** and watch the game
**solve it step by step**, naming each stage and each move.

Team: Abdul Wasy (26K-0023), Abdul Hayee (26K-0026), Fiza Zafar (26K-0048)

## Controls
| Key | Action |
|---|---|
| U D F B L R | turn that face (hold Shift = other direction) |
| S | scramble |
| Space | reset |
| Enter | **solve for me** |
| P / N / C | pause / one step / cancel the solver |
| + / - | animation speed |
| V | camera follows the solver stage (on/off) |
| mouse drag, arrows, wheel | look around, zoom |

## Build (Windows)
1. Install raylib (official Windows installer, raylib.com).
2. In the terminal: `$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path`
3. In `build.bat` set `RAYLIB=` to the folder containing `raylib.h` and `libraylib.a`.
4. Run `build.bat`, then `game.exe`. `run_tests.bat` runs the tests (no raylib needed).

## Files and owners
| Files | Owner | Part |
|---|---|---|
| `src/cube.*`, `src/solver.*`, `tests/tests_cube_solver.c` | Abdul Wasy | the cube and the solver |
| `src/render.*`, `src/hud.*`, docs | Fiza Zafar | 3D drawing, camera, text panels |
| `src/game.*`, `src/input.*`, `src/main.c`, `tests/tests_game.c` | Abdul Hayee | game rules, keys, main loop |

Details, work order and review rules: `docs/TEAM_PLAN.md`.
How the solver works: `docs/HOW_THE_SOLVER_WORKS.md`.
No structs and no pointers of our own: global variables, arrays and functions.
