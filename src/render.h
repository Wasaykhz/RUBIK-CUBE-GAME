/* render.h - Fiza Zafar (26K-0048)
   3D drawing of the cube and the camera. Only reads the cube and the game variables. */
#ifndef RENDER_H
#define RENDER_H

void renderInit(void);              /* set up the camera once        */
void cameraUpdate(float dt);        /* move the camera (uses input.h's dyaw, dpitch, dzoom) */
void drawScene(void);               /* draw the cube, with the turning layer animated */

#endif
