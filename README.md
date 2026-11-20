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

## How to build it (Windows)
1. Install raylib with the official Windows installer from raylib.com.
2. In the VS Code terminal: `$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path`
3. In `build.bat` the `RAYLIB` line must point to the folder that has `raylib.h` and
   `libraylib.a`. This path is different on each computer, so change it to match yours.
4. Run `build.bat`, then run `game.exe`.

If you do not want to use `build.bat`, this is the command it runs (change the raylib path):
```
gcc src/main.c src/cube.c src/solver.c src/game.c src/input.c src/render.c src/hud.c -o game.exe -std=c99 -Wall -Wextra -I src -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
```

## Files and who wrote them
| Files | Written by | Part |
|---|---|---|
| `src/cube.*`, `src/solver.*` | Abdul Wasy | the cube and the solver |
| `src/render.*`, `src/hud.*` | Fiza Zafar | 3D model of the cube, camera, text on the screen |
| `src/game.*`, `src/input.*`, `src/main.c` | Abdul Hayee | controls, game rules, main loop |

Each frame, `main.c` runs: `readInput` -> `updateGame` -> `cameraUpdate` -> `drawScene` -> `drawText`.

We kept the code simple on purpose: global variables, arrays and functions. We did not
declare any structs or pointers ourselves (raylib's own types such as `Vector3` and `Color`
are used as they are).
