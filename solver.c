/* solver.c - Abdul Wasy (26K-0023)
   solve() reads the global array cube and fills sol[] with the moves. */
#include <stdio.h>
#include <string.h>
#include "cube.h"
#include "solver.h"

/* We solve it the way a beginner does by hand, layer by layer.
   Stages: 0 bottom cross, 1 bottom corners, 2 middle layer, 3 top cross,
   4 turn the top corners, 5 place the top corners, 6 place the top edges.
   In each stage we try short sequences of moves (single turns or known
   algorithms) until the goal of that stage is true. */

int sol[700], nsol, stage_start[8];

const char STAGE[7][24] = { "1. Bottom cross", "2. Bottom corners", "3. Middle layer",
                            "4. Top cross", "5. Turn top corners", "6. Place corners", "7. Place edges" };
const char HINT[7][56] = { "Bring the 4 bottom edge pieces into place.", "Insert the 4 bottom corners.",
                           "Slide the 4 middle edges into place.", "Make a cross on the top face.",
                           "Turn the top corners until the top is one colour.",
                           "Move the top corners to their right places.", "Move the last 4 edges into place." };

static char alg[60][48];    /* the building blocks of the current stage */
static char kind[60];       /* its face letter if it is one single turn, else '-' */
static int  nalg, path[12];
static int  cs[27][3], cn[27];                  /* stickers of each little cube */
static int  fe[4], fc[4], me[4], te[4], tc[4];  /* edges/corners: first layer, middle, top */
static int  ready = 0;

static void init(void)
{
    int i, id, y, ne[3] = {0,0,0}, nfc = 0, ntc = 0;
    if (ready) return;
    ready = 1;
    for (i = 0; i < 54; i++) {                  /* group stickers by little cube */
        id = (P[i][0]+1)*9 + (P[i][1]+1)*3 + (P[i][2]+1);
        cs[id][cn[id]++] = i;
    }
    for (id = 0; id < 27; id++) {
        y = id / 3 % 3 - 1;
        if (cn[id] == 2) {                      /* an edge: 2 stickers */
            if (y == -1)     fe[ne[0]++] = id;
            else if (y == 0) me[ne[1]++] = id;
            else             te[ne[2]++] = id;
        }
        if (cn[id] == 3) { if (y == -1) fc[nfc++] = id; else tc[ntc++] = id; }
    }
}

/* piece solved: every sticker has the colour of its face centre */
static int ok(int s[], int id)
{
    for (int i = 0; i < cn[id]; i++)
        if (s[cs[id][i]] != s[cs[id][i] / 9 * 9 + 4]) return 0;
    return 1;
}

/* only the sticker on the top face must show the top colour */
static int upok(int s[], int id)
{
    for (int i = 0; i < cn[id]; i++)
        if (cs[id][i] < 9) return s[cs[id][i]] == s[4];
    return 0;
}

/* is the goal of this stage reached (and all earlier work still intact)? */
static int goal(int s[], int stage, int k)
{
    int i;
    for (i = 0; i < (stage == 0 ? k + 1 : 4); i++) if (!ok(s, fe[i])) return 0;
    if (stage == 0) return 1;
    for (i = 0; i < (stage == 1 ? k + 1 : 4); i++) if (!ok(s, fc[i])) return 0;
    if (stage == 1) return 1;
    for (i = 0; i < (stage == 2 ? k + 1 : 4); i++) if (!ok(s, me[i])) return 0;
    if (stage == 2) return 1;
    for (i = 0; i < 4; i++) if (!upok(s, te[i])) return 0;
    if (stage == 3) return 1;
    for (i = 0; i < 4; i++) if (!upok(s, tc[i])) return 0;
    if (stage == 4) return 1;
    for (i = 0; i < 4; i++) if (!ok(s, tc[i])) return 0;
    if (stage == 5) return 1;
    for (i = 0; i < 4; i++) if (!ok(s, te[i])) return 0;
    return 1;
}

/* carry out an algorithm such as "R U R' U2" on s (and write it to the solution if rec) */
static void play(int s[], const char a[], int rec)
{
    int i = 0, f, cw, times;
    while (a[i]) {
        if (a[i] == ' ') { i++; continue; }
        for (f = 0; "UDFBLR"[f] != a[i]; f++) ;
        i++;
        cw = 1;  times = 1;
        if (a[i] == '\'')      { cw = 0; i++; }
        else if (a[i] == '2')  { times = 2; i++; }
        while (times--) {
            turn(s, f, cw);
            if (rec && nsol < 699) sol[nsol++] = f * 2 + !cw;
        }
    }
}

static void add(const char a[])
{
    strcpy(alg[nalg], a);
    kind[nalg] = (strlen(a) <= 2) ? a[0] : '-';
    nalg++;
}

static char rot(char c)     /* turn the algorithm to the next side: F->R->B->L->F */
{
    switch (c) { case 'F': return 'R'; case 'R': return 'B';
                 case 'B': return 'L'; case 'L': return 'F'; }
    return c;
}

static void addrot(const char a[])       /* add the algorithm for all 4 sides */
{
    char b[48];
    strcpy(b, a);
    for (int r = 0; r < 4; r++) {
        add(b);
        for (int i = 0; b[i]; i++) b[i] = rot(b[i]);
    }
}

static char opposite(char c)
{
    switch (c) { case 'U': return 'D'; case 'D': return 'U'; case 'F': return 'B';
                 case 'B': return 'F'; case 'L': return 'R'; case 'R': return 'L'; }
    return '-';
}

static void sets(int stage)             /* choose the building blocks of a stage */
{
    char t[48];
    int i;
    nalg = 0;
    if (stage == 0) {
        for (i = 0; i < 6; i++) {
            sprintf(t, "%c", "UDFBLR"[i]);  add(t);
            sprintf(t, "%c'", "UDFBLR"[i]); add(t);
            sprintf(t, "%c2", "UDFBLR"[i]); add(t);
        }
        return;
    }
    add("U"); add("U'"); add("U2");
    if (stage == 1)
        for (i = 0; i < 4; i++) {
            sprintf(t, "%c U %c' U'", "FRBL"[i], "FRBL"[i]); add(t);
            sprintf(t, "%c' U' %c U", "FRBL"[i], "FRBL"[i]); add(t);
        }
    if (stage == 2) { addrot("U R U' R' U' F' U F"); addrot("U' L' U L U F U' F'"); }
    if (stage == 3) { addrot("F R U R' U' F'");     addrot("F U R U' R' F'"); }
    if (stage == 4) { addrot("R U R' U R U2 R'");   addrot("R U2 R' U' R U' R'"); }
    if (stage == 5) { addrot("U R U' L' U R' U' L"); addrot("L' U R U' L U R' U"); }
    if (stage == 6) { addrot("R U' R U R U R U' R' U' R2");
                      addrot("R2 U R U R' U' R' U' R' U R'"); }
}

/* try every sequence of exactly maxd blocks; 1 if one reaches the goal */
static int dfs(int s[], int depth, int maxd, char last, int stage, int k)
{
    int t[54], i, j;
    if (depth == maxd) return goal(s, stage, k);
    for (i = 0; i < nalg; i++) {
        if (kind[i] != '-' && last != '-' &&
            (kind[i] == last || (kind[i] == opposite(last) && kind[i] < last)))
            continue;                               /* pointless order of turns */
        for (j = 0; j < 54; j++) t[j] = s[j];
        play(t, alg[i], 0);
        path[depth] = i;
        if (dfs(t, depth + 1, maxd, kind[i], stage, k)) return 1;
    }
    return 0;
}

/* remove pointless moves: U U' disappears, U U U becomes U' */
static void tidy(int from)
{
    int out[700], n = 0, i;
    for (i = from; i < nsol; i++) {
        if (n > 0 && out[n-1] / 2 == sol[i] / 2 && out[n-1] % 2 != sol[i] % 2) { n--; continue; }
        out[n++] = sol[i];
        if (n >= 3 && out[n-1] == out[n-2] && out[n-2] == out[n-3]) { n -= 3; out[n++] = sol[i] ^ 1; }
    }
    for (i = 0; i < n; i++) sol[from + i] = out[i];
    nsol = from + n;
}

int solve(void)
{
    static int pieces[7] = { 4, 4, 4, 1, 1, 1, 1 };
    static int maxd[7]   = { 8, 9, 6, 6, 7, 6, 6 };
    int s[54], stage, k, d, i;

    init();
    for (i = 0; i < 54; i++) s[i] = cube[i];
    nsol = 0;
    for (stage = 0; stage < 7; stage++) {
        stage_start[stage] = nsol;
        sets(stage);
        for (k = 0; k < pieces[stage]; k++) {
            for (d = 0; d <= maxd[stage]; d++)
                if (dfs(s, 0, d, '-', stage, k)) break;
            if (d > maxd[stage]) return 0;
            for (i = 0; i < d; i++) play(s, alg[path[i]], 1);
        }
        tidy(stage_start[stage]);
    }
    stage_start[7] = nsol;
    return is_solved(s);
}
