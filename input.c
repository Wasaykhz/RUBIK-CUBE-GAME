/* input.c - Abdul Hayee (26K-0026), keyboard and mouse */
#include "raylib.h"
#include "game.h"
#include "input.h"

float dyaw, dpitch, dzoom;
const int KEYS[6] = { KEY_U, KEY_D, KEY_F, KEY_B, KEY_L, KEY_R };   /* same order as the faces */

void readInput(float dt)
{
    int i, shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

    for (i = 0; i < 6; i++)
        if (IsKeyPressed(KEYS[i])) playerMove(i * 2 + shift);

    if (IsKeyPressed(KEY_S))      scramble();
    if (IsKeyPressed(KEY_SPACE))  resetGame();
    if (IsKeyPressed(KEY_ENTER))  startSolve();
    if (IsKeyPressed(KEY_P))      togglePause();
    if (IsKeyPressed(KEY_N))      stepOnce();
    if (IsKeyPressed(KEY_C))      cancelSolve();
    if (IsKeyPressed(KEY_V))      follow = !follow;
    if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))      changeSpeed(1.25f);
    if (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT)) changeSpeed(0.8f);

    dyaw = 0;  dpitch = 0;
    if (IsKeyDown(KEY_LEFT))  dyaw   -= 1.5f * dt;
    if (IsKeyDown(KEY_RIGHT)) dyaw   += 1.5f * dt;
    if (IsKeyDown(KEY_UP))    dpitch += 1.5f * dt;
    if (IsKeyDown(KEY_DOWN))  dpitch -= 1.5f * dt;
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 d = GetMouseDelta();
        dyaw   -= d.x * 0.01f;
        dpitch += d.y * 0.01f;
    }
    dzoom = -GetMouseWheelMove() * 0.6f;
}
