/* main.c - Abdul Hayee (26K-0026)
   Opens the window and runs the main loop:
   read input, update the game, move the camera, draw. */
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#include "game.h"
#include "input.h"
#include "render.h"
#include "hud.h"

int main(void)
{
    float dt;

    srand((unsigned)time(NULL));
    gameInit();
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1600, 900, "3D Interactive Rubik's Cube");
    SetTargetFPS(60);
    renderInit();

    while (!WindowShouldClose()) {
        dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;             /* avoid big jumps */

        readInput(dt);
        updateGame(dt);
        cameraUpdate(dt);

        BeginDrawing();
        ClearBackground((Color){ 30, 33, 42, 255 });
        drawScene();
        drawText();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
