# 3D Rubik’s Cube

A 3D puzzle game and seven-stage solver built in C with raylib at FAST-NUCES Karachi. Scramble the cube, solve it by hand, or watch the solver turn one face at a time.

![A scrambled cube solved in stages with pause and single-step playback](https://github.com/user-attachments/assets/745e4344-422b-4443-b593-f553fd600871)

*Accelerated playback from the game's renderer. The panel on the right tracks the seven stages of the solution.*

## Team

| Contributor | Work |
| --- | --- |
| [Abdul Wasy Khanzada](https://github.com/Wasaykhz) | Cube representation, face rotations and solver |
| Fiza Zafar | 3D rendering, camera and on-screen display |
| Abdul Hayee | Game logic, input and main loop |

## Try it

Press **S** to scramble and **Enter** to start the solver. Press **P** to pause, then **N** to step through the next move. The right panel shows the current stage, the move in progress and the upcoming turns.

| Control | Action |
| --- | --- |
| U, D, F, B, L, R | Turn a face. Hold Shift to reverse the turn. |
| S / Space | Scramble / reset |
| Enter | Start solving |
| P / N / C | Pause or resume / step once while paused / cancel |
| + / − | Adjust turn speed |
| V | Toggle the camera that follows the solver |
| Mouse drag or arrow keys / scroll wheel | Orbit / zoom |

## How the solver works

[Cube logic](src/cube.c) tracks 54 stickers. Each has a position and an outward direction. At startup, the program calculates where every sticker moves during a clockwise turn of each face. A reverse turn uses the same mapping three times.

The [solver](src/solver.c) works on a copy of the scrambled cube. It builds the bottom cross, places the bottom corners and solves the middle layer. It then forms the top cross, turns the top corners, places those corners and finally places the top edges.

At each stage, it searches short sequences first and checks that earlier work is preserved. It removes redundant turns before the game plays back the solution. The search has a depth limit for each stage and does not guarantee the shortest solution.

## Build on Windows

Install [raylib](https://www.raylib.com/) with its bundled GCC toolchain. The team’s [build script](build.bat) expects the headers and static library in `C:/raylib/raylib/src`. If your installation is elsewhere, update `RAYLIB` in the script and the compiler path below.

Run these commands in PowerShell from the repository root.

```powershell
$env:Path = "C:\raylib\w64devkit\bin;" + $env:Path
.\build.bat
.\game.exe
```

If the compiler cannot find `raylib.h`, check the include path in the script. For linker errors, run `where.exe gcc` and confirm the bundled compiler is first.

## Test the solver

The [test program](tests/test_solver.c) runs without a graphics window or raylib. It checks each face against its inverse and four successive quarter turns. It then scrambles the cube 100 times, replays each solution and compares all 54 stickers with the solved state.

```sh
gcc -std=c99 -O2 -Wall -Wextra -I src tests/test_solver.c src/cube.c src/game.c src/solver.c -o test_solver
```

Run `./test_solver` on Linux or macOS, or `.\test_solver.exe` in PowerShell. A failed check returns a nonzero exit code. The random seed is fixed at 42, although different C libraries can produce different sequences.
