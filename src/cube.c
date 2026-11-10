/* cube.c - Abdul Wasy (26K-0023)
   Positions of the stickers, turning a face, checking if the cube is solved.
   Nothing in this file knows about graphics or keys. */
#include "cube.h"

int cube[54];
int FN[6][3] = { {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1}, {-1,0,0}, {1,0,0} };
int P[54][3], N[54][3];
static int perm[6][54];     /* perm[face][j] = where sticker j comes from after a clockwise turn */

void cube_setup(void)
{
    int f, i, j, k, r, c, x, y, z;

    /* 1. where is every sticker, and which way does it face? */
    for (i = 0; i < 54; i++) {
        f = i / 9;  r = i / 3 % 3;  c = i % 3;
        if (f == 0)      { x = c - 1; y =  1;     z = r - 1; }
        else if (f == 1) { x = c - 1; y = -1;     z = 1 - r; }
        else if (f == 2) { x = c - 1; y = 1 - r;  z =  1;    }
        else if (f == 3) { x = 1 - c; y = 1 - r;  z = -1;    }
        else if (f == 4) { x = -1;    y = 1 - r;  z = c - 1; }
        else             { x =  1;    y = 1 - r;  z = 1 - c; }
        P[i][0] = x;  P[i][1] = y;  P[i][2] = z;
        for (k = 0; k < 3; k++) N[i][k] = FN[f][k];
    }

    /* 2. a clockwise turn of face f moves every sticker in its layer.
          Turning a vector v clockwise around direction n gives
          n*(n.v) - n x v  (whole numbers only!). */
    for (f = 0; f < 6; f++) {
        int *n = FN[f];
        for (i = 0; i < 54; i++) perm[f][i] = i;            /* most stay */
        for (i = 0; i < 54; i++) {
            int *p = P[i], *q = N[i], p2[3], q2[3];
            if (p[0]*n[0] + p[1]*n[1] + p[2]*n[2] != 1) continue;   /* not in the layer */
            int dp = p[0]*n[0] + p[1]*n[1] + p[2]*n[2];
            int dq = q[0]*n[0] + q[1]*n[1] + q[2]*n[2];
            p2[0] = n[0]*dp - (n[1]*p[2] - n[2]*p[1]);
            p2[1] = n[1]*dp - (n[2]*p[0] - n[0]*p[2]);
            p2[2] = n[2]*dp - (n[0]*p[1] - n[1]*p[0]);
            q2[0] = n[0]*dq - (n[1]*q[2] - n[2]*q[1]);
            q2[1] = n[1]*dq - (n[2]*q[0] - n[0]*q[2]);
            q2[2] = n[2]*dq - (n[0]*q[1] - n[1]*q[0]);
            for (j = 0; j < 54; j++)                        /* which sticker is there now? */
                if (P[j][0]==p2[0] && P[j][1]==p2[1] && P[j][2]==p2[2] &&
                    N[j][0]==q2[0] && N[j][1]==q2[1] && N[j][2]==q2[2])
                    perm[f][j] = i;
        }
    }
    cube_reset();
}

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
