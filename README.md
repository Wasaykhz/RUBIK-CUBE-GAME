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

## Setting up raylib (Windows)
You only need to do this once on each computer.

1. Download the official raylib Windows installer from https://www.raylib.com and install it.
   By default it installs to `C:\raylib`. It includes the raylib files and a compiler
   (w64devkit), so you do not need to install anything else.
2. After installing, check that these two things exist:
   - `C:\raylib\raylib\src` containing `raylib.h` and `libraylib.a`
   - `C:\raylib\w64devkit\bin` containing `gcc.exe`
3. Get the project: clone the repository or download it as a ZIP.
   ```
   git clone https://github.com/Wasaykhz/RUBIK-CUBE-GAME.git
   cd RUBIK-CUBE-GAME
   ```

## Building and running the game
Open a terminal (for example the VS Code terminal) inside the project folder, then:

1. Put raylib's compiler first in the PATH. This must be done in every new terminal window:
   ```
   $env:Path = "C:\raylib\w64devkit\bin;" + $env:Path
   ```
2. Check that the right compiler is used. The first line printed should be
   `C:\raylib\w64devkit\bin\gcc.exe`:
   ```
   where.exe gcc
   ```
3. If raylib is not installed in `C:\raylib`, open `build.bat` and change this line to the
   folder that contains `raylib.h` and `libraylib.a` (use forward slashes):
   ```
   set RAYLIB=C:/raylib/raylib/src
   ```
4. Build the game. It should print `Build OK - run game.exe`:
   ```
   .\build.bat
   ```
5. Run the game:
   ```
   .\game.exe
   ```
   A window (1600 x 900) opens. Press S to scramble, then ENTER to watch the solver.
   The text starting with `INFO:` in the terminal is raylib's normal start-up log, not an error.

If you do not want to use `build.bat`, this is the command it runs (change the raylib path):
```
gcc src/main.c src/cube.c src/solver.c src/game.c src/input.c src/render.c src/hud.c -o game.exe -std=c99 -Wall -Wextra -I src -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
```

## Common problems
| Problem | Reason and fix |
|---|---|
| Many `undefined reference to 'InitWindow'` (or `DrawText`, `IsKeyDown`...) errors, then `Build FAILED` | The wrong compiler is being used (for example `C:\MinGW\bin\gcc.exe`). Run step 1 above in the same terminal, check with `where.exe gcc`, and build again. |
| `raylib.h: No such file or directory` | The `RAYLIB` path in `build.bat` is wrong. Set it to the folder that contains `raylib.h`. |
| `gcc` is not recognized | The PATH was not set in this terminal. Run step 1 again. |
| `game.exe` is not created | Read the first error line printed by `build.bat`; the cause is usually one of the three above. |

## Files and who wrote them
| Files | Written by | Part |
|---|---|---|
| `src/cube.*`, `src/solver.*` | Abdul Wasy | the cube and the solver |
| `src/render.*`, `src/hud.*` | Fiza Zafar | 3D model of the cube, camera, text on the screen |
| `src/game.*`, `src/input.*`, `src/main.c` | Abdul Hayee | controls, game rules, main loop |
| `build.bat` | team | builds the game with the raylib compiler |

Each frame, `main.c` runs: `readInput` -> `updateGame` -> `cameraUpdate` -> `drawScene` -> `drawText`.

We kept the code simple on purpose: global variables, arrays and functions. We did not
declare any structs or pointers ourselves (raylib's own types such as `Vector3` and `Color`
are used as they are).
