/* tests_game.c - Abdul Hayee (26K-0026), tests for game.c (no graphics needed) */
#include <stdio.h>
#include <stdlib.h>
#include "cube.h"
#include "solver.h"
#include "game.h"

void frames(int n) { for (int i = 0; i < n; i++) updateGame(1.0f / 60); }

int main(void)
{
    int bad = 0, i;
    srand(3);
    gameInit();

    scramble();
    for (i = 0; i < 1000 && (scrambleLeft > 0 || cur >= 0); i++) frames(1);
    if (!scrambled || is_solved(cube)) { bad++; printf("FAIL scramble\n"); }

    playerMove(5 * 2);  frames(30);
    if (moves != 1 || !running) { bad++; printf("FAIL player move / timer\n"); }

    startSolve();
    if (!solving) { bad++; printf("FAIL solver did not start\n"); }
    playerMove(0);  frames(30);
    if (moves != 1) { bad++; printf("FAIL player moves must be ignored while solving\n"); }

    togglePause();  frames(60);  i = pos;  frames(120);
    if (pos != i) { bad++; printf("FAIL pause\n"); }
    stepOnce();  frames(60);
    if (pos != i + 1) { bad++; printf("FAIL single step\n"); }
    togglePause();
    for (i = 0; i < 100000 && solving; i++) frames(1);
    frames(60);
    if (!is_solved(cube) || solving) { bad++; printf("FAIL solver did not finish solved\n"); }

    resetGame();
    if (!is_solved(cube) || moves != 0) { bad++; printf("FAIL reset\n"); }
    changeSpeed(100);  if (speed != 4) { bad++; printf("FAIL max speed\n"); }
    changeSpeed(0.0001f);  if (speed != 0.25f) { bad++; printf("FAIL min speed\n"); }

    printf("%d problems\n", bad);
    return bad != 0;
}
