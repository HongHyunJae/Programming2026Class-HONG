#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// [Condition 1] Define constants using #define
// Note: Adjust STAR_UNIT appropriately when testing ROLLS = 60, 600, 6000, 60000
#define ROLLS 6000      // Total number of dice rolls
#define FACES 6         // Number of faces on the die (1 to 6)
#define STAR_UNIT 50    // Number of rolls represented by one '*'

int main(void) {
    // [Condition 3] Declare an array to count occurrences of each face and initialize to 0
    int count[FACES] = { 0 };

    // [Condition 4] Declare a pointer variable storing the starting address of the count array
    int* p = count;

    // Calculate the expected count for each face (use double to avoid integer division)
    double expected = (double)ROLLS / FACES;

    // [Condition 2] Initialize the random seed once at the beginning of the program
    srand((unsigned)time(NULL));

    // Simulate rolling the die ROLLS times
    for (int i = 0; i < ROLLS; i++) {
        // [Condition 3] Use (rand() % FACES) directly as the array index without if/switch statements
        int index = rand() % FACES;
        count[index]++;
    }

    // Print the result table header
    printf("Dice Roll Simulation (%d rolls, Expected: %.1f)\n", ROLLS, expected);
    printf("Face  Count    Ratio(%%)  Error(%%)  Histogram\n");

    // Loop through each face (1 to 6) to calculate and display statistics
    for (int i = 0; i < FACES; i++) {
        // [Condition 4] Access array elements using pointer notation *(p + i)
        int freq = *(p + i);

        // Calculate percentage ratio and error rate (%) compared to expected count
        double ratio = ((double)freq / ROLLS) * 100.0;
        double error = ((freq - expected) / expected) * 100.0;

        // [Condition 5] Calculate the number of stars by dividing count by STAR_UNIT
        int stars = freq / STAR_UNIT;

        // Print face number, count, ratio (2 decimal places), and signed error rate (2 decimal places)
        printf("%-4d  %-7d  %-8.2f  %+8.2f  ", i + 1, freq, ratio, error);

        // Print the histogram using '*'
        for (int j = 0; j < stars; j++) {
            printf("*");
        }
        printf("\n");
    }

    return 0;
}
