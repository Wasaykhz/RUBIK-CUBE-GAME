/* Run the game logic without opening a window or linking raylib. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cube.h"
#include "solver.h"
#include "game.h"

enum { TRIALS = 100, SEED = 42 };

int main(void)
{
    int solved[54], original[54];
    gameInit();
    memcpy(solved, cube, sizeof solved);

    /* Distinct sticker labels catch swaps between stickers of the same colour. */
    for (int i = 0; i < 54; i++) original[i] = i;
    for (int face = 0; face < 6; face++) {
        memcpy(cube, original, sizeof original);
        turn(cube, face, 1);
        if (memcmp(cube, original, sizeof original) == 0) {
            fprintf(stderr, "No movement on face %d\n", face);
            return 1;
        }
        turn(cube, face, 0);
        if (memcmp(cube, original, sizeof original) != 0) {
            fprintf(stderr, "Inverse failed on face %d\n", face);
            return 1;
        }
        for (int i = 0; i < 4; i++) turn(cube, face, 1);
        if (memcmp(cube, original, sizeof original) != 0) {
            fprintf(stderr, "Four turns failed on face %d\n", face);
            return 1;
        }
    }
    puts("All six faces passed the inverse and four-turn checks.");

    srand(SEED);
    for (int trial = 1; trial <= TRIALS; trial++) {
        resetGame();
        scramble();
        /* Let the queue finish, with a limit in case a future change stalls it. */
        for (int frame = 0; frame < 100 && !scrambled; frame++) updateGame(0.1f);
        if (!scrambled || is_solved(cube) || !solve()) {
            fprintf(stderr, "Scramble or solver failed on trial %d\n", trial);
            return 1;
        }
        for (int i = 0; i < nsol; i++) {
            if (sol[i] < 0 || sol[i] >= 12) {
                fprintf(stderr, "Invalid move on trial %d\n", trial);
                return 1;
            }
            turn(cube, sol[i] / 2, sol[i] % 2 == 0);
        }
        if (memcmp(cube, solved, sizeof solved) != 0) {
            fprintf(stderr, "Replay failed on trial %d\n", trial);
            return 1;
        }
    }
    printf("Solved %d/%d scrambles (seed %d).\n", TRIALS, TRIALS, SEED);
    return 0;
}
