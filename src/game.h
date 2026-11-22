/* game.h - Abdul Hayee (26K-0026)
   A move is one number: face*2 + 0 for clockwise, face*2 + 1 for anticlockwise.
   The other files only read these variables and use the functions to change the game. */
#ifndef GAME_H
#define GAME_H

extern int   cur, curKind;          /* turn being animated now (-1 = none); kind 0 player, 1 scramble, 2 solver */
extern float turnTime, turnLen;     /* seconds into the turn / how long the turn lasts */
extern float speed;                 /* animation speed, 1 = normal */
extern int   moves, running, scrambled, scrambleLeft;
extern float timer;                 /* seconds */
extern int   solving, paused, pos;  /* solver mode; pos = number of solver moves shown so far */
extern int   follow, userCam;       /* camera follows the solver / player moved the camera */
extern char  msg[100];              /* message line shown at the bottom */

void gameInit(void);
void playerMove(int move);          /* the player asked for a turn */
void scramble(void);
void resetGame(void);
void startSolve(void);              /* "solve for me" */
void togglePause(void);
void stepOnce(void);                /* one solver move while paused */
void cancelSolve(void);
void changeSpeed(float factor);
void updateGame(float dt);          /* call once per frame */
int  currentStage(void);            /* stage (0..6) of the solver move being shown */

#endif
