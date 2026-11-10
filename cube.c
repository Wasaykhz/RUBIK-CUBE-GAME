/* cube.c - Abdul Wasy (26K-0023)
   Positions of the stickers, turning a face, checking if the cube is solved. */

#include "cube.h"

int cube[54];
int FN[6][3] = { {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1}, {-1,0,0}, {1,0,0} };
int P[54][3], N[54][3];
static int perm[6][54];     /* perm[face][j] = where sticker j comes from after a clockwise turn */

void cube_setup(void) {}

void cube_reset(void)
{
    for (int i = 0; i < 54; i++) cube[i] = i / 9;
}

void turn(int a[], int face, int cw)
{
    int old[54], t, i;
    for (t = 0; t < (cw ? 1 : 3); t++) {        /* anticlockwise = 3 x clockwise */
        for (i = 0; i < 54; i++) old[i] = a[i];
        for (i = 0; i < 54; i++) a[i] = old[perm[face][i]];
    }
}

int is_solved(int a[])
{
    for (int i = 0; i < 54; i++)
        if (a[i] != a[i / 9 * 9 + 4]) return 0;     /* must match its face centre */
    return 1;
}
