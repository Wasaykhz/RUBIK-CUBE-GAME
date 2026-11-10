/* render.c - Fiza Zafar (26K-0048)
   Draws the cube in 3D (27 small cubes with 54 stickers), animates the turning
   layer and moves the camera. */
#include <math.h>
#include "raylib.h"
#include "rlgl.h"
#include "cube.h"
#include "game.h"
#include "input.h"
#include "solver.h"
#include "render.h"

/* colours 0..5 = the six face colours (white, yellow, green, blue, orange, red) */
const Color PAL[6] = { {240,240,240,255}, {250,215,20,255}, {40,160,70,255},
                       {40,90,190,255}, {245,140,30,255}, {210,45,45,255} };

Camera3D cam;
float yaw = 0.8f, pitch = 0.55f, dist = 9.0f;

void renderInit(void)
{
    cam.target = (Vector3){ 0, 0, 0 };
    cam.up = (Vector3){ 0, 1, 0 };
    cam.fovy = 45;
    cam.projection = CAMERA_PERSPECTIVE;
}

void cameraUpdate(float dt)
{
    if (dyaw != 0 || dpitch != 0) userCam = 1;
    yaw += dyaw;
    pitch += dpitch;
    dist += dzoom;

    if (solving && follow && !userCam) {            /* look from below for the bottom stages */
        int s = currentStage();
        float target = (s <= 1) ? -0.6f : (s == 2 ? 0.1f : 0.7f);
        pitch += (target - pitch) * fminf(3 * dt, 1);
    }
    pitch = fmaxf(-1.4f, fminf(1.4f, pitch));       /* never flip over the top */
    dist = fmaxf(5, fminf(16, dist));
    cam.position = (Vector3){ dist * cosf(pitch) * sinf(yaw), dist * sinf(pitch),
                              dist * cosf(pitch) * cosf(yaw) };
}

/* is this little cube (x,y,z) in the layer of face f? */
static int inLayer(int x, int y, int z, int f)
{
    return x * FN[f][0] + y * FN[f][1] + z * FN[f][2] == 1;
}

/* tf = -1: draw everything. Otherwise draw only the pieces inside (want=1)
   or outside (want=0) the layer of face tf. */
static void drawPieces(int tf, int want)
{
    int x, y, z, i;
    for (x = -1; x <= 1; x++)
        for (y = -1; y <= 1; y++)
            for (z = -1; z <= 1; z++)
                if (tf < 0 || inLayer(x, y, z, tf) == want)
                    DrawCube((Vector3){ x, y, z }, 0.96f, 0.96f, 0.96f, (Color){ 20, 20, 20, 255 });
    for (i = 0; i < 54; i++)
        if (tf < 0 || inLayer(P[i][0], P[i][1], P[i][2], tf) == want)
            DrawCube((Vector3){ P[i][0] + N[i][0] * 0.5f, P[i][1] + N[i][1] * 0.5f, P[i][2] + N[i][2] * 0.5f },
                     N[i][0] ? 0.04f : 0.84f, N[i][1] ? 0.04f : 0.84f, N[i][2] ? 0.04f : 0.84f,
                     PAL[cube[i]]);
}

void drawScene(void)
{
    BeginMode3D(cam);
    if (cur < 0) drawPieces(-1, 0);
    else {
        float p = turnTime / turnLen, angle;
        if (p > 1) p = 1;
        p = p * p * (3 - 2 * p);                    /* smooth start and stop */
        angle = (cur % 2 == 0 ? -90.0f : 90.0f) * p;   /* clockwise = negative angle */
        drawPieces(cur / 2, 0);                     /* pieces that stay  */
        rlPushMatrix();
        rlRotatef(angle, FN[cur / 2][0], FN[cur / 2][1], FN[cur / 2][2]);
        drawPieces(cur / 2, 1);                     /* pieces that turn  */
        rlPopMatrix();
    }
    EndMode3D();
}
