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

## Files and who wrote them
| Files | Written by | Part |
|---|---|---|
| `src/cube.*`, `src/solver.*` | Abdul Wasy | the cube and the solver |
| `src/render.*`, `src/hud.*`, docs | Fiza Zafar | 3D model of the cube, camera, text on the screen |
| `src/game.*`, `src/input.*`, `src/main.c` | Abdul Hayee | controls, game rules, main loop |
