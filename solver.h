/* solver.h - Abdul Wasy (26K-0023)
   Used by game.c (solve) and hud.c (stage names). */
#ifndef SOLVER_H
#define SOLVER_H
/* A move is stored as one number: face*2 + (0 = clockwise, 1 = anticlockwise) */
extern int sol[700];        /* the solution: list of moves                  */
extern int nsol;            /* how many moves                               */
extern int stage_start[8];  /* index of the first move of each of 7 stages  */

extern const char STAGE[7][24];  /* short name of each stage */
extern const char HINT[7][56];   /* one-line explanation of each stage */

int solve(void);            /* solves the cube in "cube"; 1 = ok, 0 = failed */
#endif
