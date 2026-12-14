#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROLLS 60        // Total number of dice rolls
#define FACES 6         // Number of faces on the die
#define STAR_UNIT 1     // 1 star represents 1 roll

int main(void) {
    int count[FACES] = { 0 };
    int* p = count;
    double expected = (double)ROLLS / FACES;

    srand((unsigned)time(NULL));

    for (int i = 0; i < ROLLS; i++) {
        int index = rand() % FACES;
        count[index]++;
    }

    printf("Dice Roll Simulation (%d rolls, Expected: %.1f)\n", ROLLS, expected);
    printf("Face  Count    Ratio(%%)  Error(%%)  Histogram\n");

    for (int i = 0; i < FACES; i++) {
        int freq = *(p + i);
        double ratio = ((double)freq / ROLLS) * 100.0;
        double error = ((freq - expected) / expected) * 100.0;
        int stars = freq / STAR_UNIT;

        printf("%-4d  %-7d  %-8.2f  %+8.2f  ", i + 1, freq, ratio, error);
        for (int j = 0; j < stars; j++) {
            printf("*");
        }
        printf("\n");
    }

    return 0;
}
