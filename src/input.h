/* input.h - Abdul Hayee (26K-0026)
   Reads the keys and the mouse and calls the game functions.
   dyaw, dpitch and dzoom tell the camera how the player wants to move it this frame. */
#ifndef INPUT_H
#define INPUT_H

extern float dyaw, dpitch, dzoom;   /* camera change requested this frame */

void readInput(float dt);           /* call once per frame */

#endif
