# 3D Interactive Rubik's Cube Game (C + raylib)

This is our Programming Fundamentals project. It is a 3D Rubik's Cube written in C with
raylib. The player can turn the faces, scramble the cube, or press ENTER and let the game
solve it step by step. While it solves, the screen shows the stage it is in, the current
move and the moves coming next.

Team: Abdul Wasy (26K-0023), Abdul Hayee (26K-0026), Fiza Zafar (26K-0048)

## Controls
| Key | Action |
|---|---|
| U D F B L R | turn that face (hold Shift for the other direction) |
| S | scramble |
| Space | reset |
| Enter | solve the cube step by step |
| P / N / C | pause / one single step / cancel the solver |
| + / - | animation speed |
| V | camera follows the solver stage (on/off) |
| mouse drag, arrow keys, wheel | look around, zoom |

## How we build it (Windows)
1. Install raylib with the official Windows installer from raylib.com.
2. In the VS Code terminal: `$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path`
3. In `build.bat` the RAYLIB line must point to the folder that has `raylib.h` and `libraylib.a`.
   This path is different on each of our computers, so we do not commit our own edit.
4. Run `build.bat`, then `game.exe`.

`run_tests.bat` runs our tests. They do not need raylib.

## Files and who wrote them
| Files | Written by | Part |
|---|---|---|
| `src/cube.*`, `src/solver.*`, `tests/tests_cube_solver.c` | Abdul Wasy | the cube and the solver |
| `src/render.*`, `src/hud.*`, docs | Fiza Zafar | 3D model of the cube, camera, text on the screen |
| `src/game.*`, `src/input.*`, `src/main.c`, `tests/tests_game.c` | Abdul Hayee | controls, game rules, main loop |

More about the split and our work order is in `docs/TEAM_PLAN.md`.
How the solver works is in `docs/HOW_THE_SOLVER_WORKS.md`.

We kept the code simple on purpose: global variables, arrays and functions. We did not use
structs or pointers of our own.
