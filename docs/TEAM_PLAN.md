# Our team plan

We split the project into three parts so each of us has files of our own. Every source file
starts with a comment that says who wrote it. One person owns one file. If someone needs a
change in another person's file, they ask the owner. Each pull request is reviewed by a
teammate.

| Member | Part | Files | Lines (about) |
|---|---|---|---|
| Abdul Wasy (26K-0023) | the cube and the solver | `cube.h/.c`, `solver.h/.c`, `tests/tests_cube_solver.c` | 320 |
| Fiza Zafar (26K-0048) | the 3D model of the cube and what is on the screen | `render.h/.c`, `hud.h/.c`, README, docs, screenshots | 150 + docs |
| Abdul Hayee (26K-0026) | controls and game rules | `game.h/.c`, `input.h/.c`, `main.c`, `tests/tests_game.c` | 265 |

Fiza's part has the fewest lines but the hardest ideas (3D, camera, animation), so it also includes the
documents and screenshots. If the work feels uneven later we can move a small piece, for
example `hud.c`, and change the name at the top of the file.

## How the parts connect

```
main.c (Hayee)   each frame:  readInput -> updateGame -> cameraUpdate -> drawScene -> drawText
  input.c (Hayee)  calls  game.c (Hayee)  calls  solver.c and cube.c (Wasy)
  render.c and hud.c (Fiza)  only READ the cube array and the game variables
```
Only `cube.c` changes the stickers of the cube (through `turn`). No other file writes to the
`cube` array.

## What each header offers (we do not rename these without telling the others)

| Header | Offers |
|---|---|
| `cube.h` | `cube[54]`, `FN`, `P`, `N`, `cube_setup()`, `cube_reset()`, `turn(a, face, cw)`, `is_solved(a)` |
| `solver.h` | `solve()`, `sol[]`, `nsol`, `stage_start[]`, `STAGE[]`, `HINT[]` |
| `game.h` | the game variables (read only for the others) and `playerMove`, `scramble`, `resetGame`, `startSolve`, `togglePause`, `stepOnce`, `cancelSolve`, `changeSpeed`, `updateGame`, `currentStage` |
| `input.h` | `readInput(dt)`, `dyaw`, `dpitch`, `dzoom` |
| `render.h` | `renderInit()`, `cameraUpdate(dt)`, `drawScene()` |
| `hud.h` | `drawText()` |

A move is one number: `face*2` for clockwise or `face*2 + 1` for anticlockwise.
Faces: 0 U, 1 D, 2 F, 3 B, 4 L, 5 R. A sticker number is `face*9 + row*3 + col`.

---

## Abdul Wasy: the cube and the solver

Files: `cube.c` (where every sticker is in 3D, `perm` built in `cube_setup`, `turn`,
`is_solved`) and `solver.c` (`goal`, `sets`, `dfs`, `solve`, `tidy`).

Work order:
1. Branch `feature/wasy-cube`. Read `cube.c`, run the cube tests and turn a face by hand on
   paper. Done when the face turn tests pass on all three computers.
2. Branch `feature/wasy-solver`. Understand stage 0 (the cross) first, then the others.
   Done when `run_tests.bat` shows `0 problems` for the 2000 random cubes.
3. Optional: shorter solutions by adding more algorithms in `sets()`.

Needs to be able to explain in the demo:
- why four clockwise turns bring the cube back to the start
- how `perm` is calculated from the 3D positions
- what a stage goal is and why earlier stages are not destroyed
- what iterative deepening means in `dfs`

Reviews: Fiza's `render.c`.

## Fiza Zafar: 3D model of the cube and the screen

Files: `render.c` (colours in `PAL`, the camera in `cameraUpdate`, the 27 black cubes and 54
stickers, the turning animation in `drawScene`) and `hud.c` (time, moves, the seven stages,
the current move, the next 8 moves, messages). Also the README, `docs/` and the screenshots.

Work order:
1. Branch `feature/fiza-render`. First a window with one cube and a camera, then the 27 small
   cubes, then the stickers coloured from `cube[]`. Done when the picture matches the
   console print after a few turns.
2. Branch `feature/fiza-animation`. Draw the turning layer with `rlRotatef`. Done when four
   presses of one face look like four smooth quarter turns and end exactly on the new picture.
3. Branch `feature/fiza-hud`. The text and the stage list. Done when the right stage is
   highlighted while the solver runs.
4. Branch `feature/fiza-docs`. README, screenshots and the results of the manual tests.

Needs to be able to explain:
- why the pieces that stay and the pieces that turn are drawn separately
- why a clockwise turn is a negative angle (`angle = -90 * progress`)
- what `P[i]` and `N[i]` mean and why a sticker is drawn at `P + N * 0.5`
- how the camera position comes from `yaw`, `pitch` and `dist`

Reviews: Hayee's `input.c` and `game.c`.

## Abdul Hayee: controls and game rules

Files: `input.c` (all keys and the mouse), `game.c` (the queue of waiting moves, the animation
clock, move counter, timer, scramble, reset and the solve mode with pause, one step, cancel
and speed), `main.c` (the main loop) and `tests/tests_game.c`.

Work order:
1. Branch `feature/hayee-main-loop`. The empty window and the loop, then `input.c` printing
   the key that was pressed. Done when each key prints once per press.
2. Branch `feature/hayee-game`. `playerMove`, the queue, counters, timer, scramble and reset.
   Done when `tests_game.c` passes.
3. Branch `feature/hayee-solve-mode`. `startSolve`, `togglePause`, `stepOnce`, `cancelSolve`
   and speed. Done when a scrambled cube is solved by the solver and ends solved.
4. Integration: connect everything in `main.c` and run the final test plan.

Needs to be able to explain:
- the main loop: read input, update, draw, 60 times a second
- why a move waits in the queue until the one before it has finished
- why the keys for turning are ignored while the solver runs
- the difference between `IsKeyPressed` (once) and `IsKeyDown` (every frame)

Reviews: Wasy's `cube.c` and `solver.c`.

---

## Order of merging into main
1. cube (Wasy)  2. main loop and input (Hayee)  3. render (Fiza)  4. game (Hayee)
5. solver (Wasy)  6. solve mode (Hayee)  7. hud (Fiza)  8. docs (Fiza)

After each merge everybody runs `git switch main`, `git pull`, `build.bat` and `run_tests.bat`.

## Pull request checklist
- [ ] It builds on the reviewer's computer.
- [ ] `run_tests.bat` shows `0 problems` twice.
- [ ] The reviewer can explain every new function.
- [ ] Only the author's own files changed.
- [ ] No `.exe` files or personal paths are committed.

## Git commands for the first branch (example: Wasy)
```
git switch main
git pull
git switch -c feature/wasy-cube
git add src/cube.h src/cube.c tests/tests_cube_solver.c
git commit -m "Add cube logic and tests"
git push -u origin feature/wasy-cube
```
Then a pull request is opened on GitHub and a teammate reviews it.
