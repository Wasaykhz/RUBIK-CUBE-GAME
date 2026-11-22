/* cube.h - Abdul Wasy (26K-0023)
   The cube itself. Used by solver.c, game.c, render.c and hud.c. */
#ifndef CUBE_H
#define CUBE_H
/* Faces: 0=U(up) 1=D(down) 2=F(front) 3=B(back) 4=L(left) 5=R(right)
   Sticker number = face*9 + row*3 + col   (54 stickers, 0..53)
   Colour numbers 0..5 = one per face, so a solved cube has cube[i] == i/9 */
extern int cube[54];        /* the real cube                              */
extern int FN[6][3];        /* direction each face points (x,y,z)         */
extern int P[54][3];        /* position of each sticker (x,y,z in -1..1)  */
extern int N[54][3];        /* direction each sticker faces               */

void cube_setup(void);                  /* call once at the start         */
void cube_reset(void);                  /* make the cube solved           */
void turn(int a[], int face, int cw);   /* turn a face of cube array a    */
int  is_solved(int a[]);                /* 1 if array a is a solved cube  */
#endif
