/* game.c - Abdul Hayee (26K-0026)
   Game rules: the queue of moves, turn timing, move counter, timer, scramble,
   reset and the solve mode. No graphics in this file. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cube.h"
#include "solver.h"
#include "game.h"

int   queue[64], queueKind[64], qn = 0;     /* moves waiting to be shown */
int   cur = -1, curKind = 0;
float turnTime = 0, turnLen = 0.25f, speed = 1.0f;
int   moves = 0, running = 0, scrambled = 0, scrambleLeft = 0;
float timer = 0;
int   solving = 0, paused = 0, step = 0, pos = 0;
int   follow = 1, userCam = 0;
char  msg[100] = "Press S to scramble. Press ENTER to watch the cube solve itself.";

void gameInit(void)
{
    cube_setup();
}

static void addMove(int m, int kind)
{
    if (qn >= 64) return;
    queue[qn] = m;  queueKind[qn] = kind;  qn++;
}

static void startMove(int m, int kind)
{
    cur = m;  curKind = kind;  turnTime = 0;
    turnLen = (kind == 1) ? 0.06f : 0.25f / speed;
}

static void takeFromQueue(void)
{
    startMove(queue[0], queueKind[0]);
    for (int i = 1; i < qn; i++) { queue[i-1] = queue[i]; queueKind[i-1] = queueKind[i]; }
    qn--;
}

static void finishMove(void)
{
    turn(cube, cur / 2, cur % 2 == 0);
    cur = -1;
    if (curKind == 0 && !solving) {                 /* a move by the player */
        moves++;
        if (is_solved(cube) && scrambled) {
            running = 0;  scrambled = 0;
            sprintf(msg, "Solved! %d moves, %.1f seconds.", moves, timer);
        }
    }
    if (curKind == 1 && --scrambleLeft == 0) {      /* last scramble move done */
        scrambled = 1;  moves = 0;  timer = 0;  running = 0;
        strcpy(msg, "Scrambled! The timer starts at the first move.");
    }
}

static void flush(void)                             /* finish all turns instantly */
{
    if (cur >= 0) finishMove();
    while (qn > 0) { takeFromQueue(); finishMove(); }
}

void playerMove(int move)
{
    if (solving || qn >= 6) return;
    addMove(move, 0);
    if (scrambled && !running && scrambleLeft == 0) running = 1;
}

void scramble(void)
{
    int last = -1, f;
    flush();
    solving = 0;  running = 0;  scrambled = 0;  scrambleLeft = 25;
    for (int i = 0; i < 25; i++) {
        do f = rand() % 6; while (f == last);       /* never the same face twice in a row */
        last = f;
        addMove(f * 2 + rand() % 2, 1);
    }
    strcpy(msg, "Scrambling...");
}

void resetGame(void)
{
    qn = 0;  cur = -1;
    cube_reset();
    moves = 0;  timer = 0;  running = 0;  scrambled = 0;  scrambleLeft = 0;  solving = 0;
    strcpy(msg, "Cube reset. Press S to scramble.");
}

void startSolve(void)
{
    flush();
    if (is_solved(cube)) { strcpy(msg, "Already solved. Press S to scramble."); return; }
    if (!solve())        { strcpy(msg, "Sorry, the solver failed."); return; }
    solving = 1;  paused = 0;  step = 0;  pos = 0;  running = 0;  userCam = 0;
}

void togglePause(void)  { if (solving) paused = !paused; }
void stepOnce(void)     { if (solving && paused) step = 1; }

void cancelSolve(void)
{
    if (!solving) return;
    solving = 0;
    strcpy(msg, "Solver stopped. Continue by hand.");
}

void changeSpeed(float factor)
{
    speed *= factor;
    if (speed < 0.25f) speed = 0.25f;
    if (speed > 4.0f)  speed = 4.0f;
}

int currentStage(void)
{
    int idx = (cur >= 0 && pos > 0) ? pos - 1 : pos, s = 6;
    if (idx >= nsol) idx = nsol - 1;
    while (s > 0 && idx < stage_start[s]) s--;
    return s;
}

void updateGame(float dt)
{
    if (running && !solving) timer += dt;
    if (cur >= 0) {
        turnTime += dt;
        if (turnTime >= turnLen) finishMove();
    }
    if (cur < 0) {
        if (qn > 0) {
            takeFromQueue();
        } else if (solving) {
            if (pos >= nsol) {
                solving = 0;  scrambled = 0;
                sprintf(msg, "The solver finished in %d moves. Press S to scramble again.", nsol);
            } else if (!paused || step) {
                startMove(sol[pos++], 2);
                step = 0;
            }
        }
    }
}
