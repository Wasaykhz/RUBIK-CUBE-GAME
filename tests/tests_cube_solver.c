/* tests_cube_solver.c - Abdul Wasy (26K-0023)
   Console tests for cube.c and solver.c, no graphics needed. */
#include <stdio.h>
#include <stdlib.h>
#include "cube.h"
#include "solver.h"

int main(void)
{
    int f, i, t, bad = 0, a[54];
    cube_setup();

    for (f = 0; f < 6; f++) {                       /* 4 turns = nothing */
        cube_reset();
        for (i = 0; i < 4; i++) turn(cube, f, 1);
        if (!is_solved(cube)) { bad++; printf("FAIL four turns, face %d\n", f); }
        turn(cube, f, 1); turn(cube, f, 0);
        if (!is_solved(cube)) { bad++; printf("FAIL turn and back, face %d\n", f); }
    }

    cube_reset();                                   /* R U R' U' six times */
    for (i = 0; i < 6; i++) { turn(cube,5,1); turn(cube,0,1); turn(cube,5,0); turn(cube,0,0); }
    if (!is_solved(cube)) { bad++; printf("FAIL R U R' U' x6\n"); }

    srand(7);                                       /* solver on random cubes */
    for (t = 0; t < 2000; t++) {
        cube_reset();
        for (i = 0; i < 1 + rand() % 60; i++) turn(cube, rand() % 6, rand() % 2);
        if (t % 5 == 0) for (i = 0; i < 200; i++) turn(cube, rand() % 6, rand() % 2);
        for (i = 0; i < 54; i++) a[i] = cube[i];
        if (!solve()) { bad++; printf("FAIL solver gave up, cube %d\n", t); continue; }
        for (i = 0; i < nsol; i++) turn(a, sol[i] / 2, sol[i] % 2 == 0);
        if (!is_solved(a)) { bad++; printf("FAIL wrong solution, cube %d\n", t); }
    }
    printf("%d problems\n", bad);
    return bad != 0;
}
