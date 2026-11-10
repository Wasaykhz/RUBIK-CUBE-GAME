/* hud.c - Fiza Zafar (26K-0048)
   Time, moves, the list of solver stages, the current and next moves,
   messages and the help text. */
#include <string.h>
#include <math.h>
#include "raylib.h"
#include "cube.h"
#include "solver.h"
#include "game.h"
#include "hud.h"

void drawText(void)
{
    int i, st = solving ? currentStage() : -1, h = GetScreenHeight(), x = GetScreenWidth() - 300;
    char name[3];
    Color white = { 235, 235, 240, 255 }, grey = { 150, 155, 170, 255 }, green = { 100, 220, 130, 255 };

    /* left: title, timer, moves */
    DrawText("3D Interactive Rubik's Cube", 20, 16, 26, white);
    DrawText(TextFormat("Time  %02d:%04.1f", (int)(timer / 60), fmod(timer, 60)), 20, 56, 22, running ? green : grey);
    DrawText(TextFormat("Moves %d", moves), 20, 84, 22, white);

    /* right: the seven stages of the solver */
    DrawText("SOLVER", x, 20, 22, (Color){ 90, 160, 255, 255 });
    for (i = 0; i < 7; i++)
        DrawText(STAGE[i], x, 54 + i * 26, 20, i < st ? green : (i == st ? white : grey));

    if (solving) {
        DrawText(TextFormat("Move %d of %d%s", pos, nsol, paused ? "  (paused)" : ""), x, 250, 18, grey);
        if (cur >= 0 && curKind == 2) {             /* the move being shown now */
            name[0] = "UDFBLR"[cur / 2];  name[1] = (cur % 2) ? '\'' : '\0';  name[2] = '\0';
            DrawText(name, x, 276, 44, green);
        }
        DrawText("Next:", x, 336, 16, grey);
        for (i = 0; i < 8 && pos + i < nsol; i++) { /* the next few moves */
            name[0] = "UDFBLR"[sol[pos + i] / 2];  name[1] = (sol[pos + i] % 2) ? '\'' : '\0';  name[2] = '\0';
            DrawText(name, x + 50 + i * 28, 336, 16, white);
        }
        DrawText(HINT[st], 20, h - 110, 18, white);
    }

    /* bottom: message and controls */
    DrawText(msg, 20, h - 84, 20, strncmp(msg, "Solved", 6) == 0 ? green : white);
    DrawText("Turn: U D F B L R (hold SHIFT = other way)   S scramble   SPACE reset   ENTER solve for me",
             20, h - 54, 16, grey);
    DrawText("P pause   N one step   C cancel   + / - speed   V camera follow   Mouse drag / arrows: look   Wheel: zoom",
             20, h - 30, 16, grey);
}
