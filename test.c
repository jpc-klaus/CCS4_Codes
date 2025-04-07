#include <stdio.h>

#define STUDENTS 10
#define COLUMN 5

int main(void) {
    int studentID[STUDENTS] = {1001, 1002, 1003, 1004, 1005, 1006, 1007, 1008, 1009, 1010};
    int scores[STUDENTS][COLUMN] = {
        {85, 90, 78, 92, 88},
        {80, 85, 90, 95, 100},
        {70, 75, 80, 85, 90},
        {60, 65, 70, 75, 80},
        {90, 92, 94, 96, 98},
        {88, 87, 86, 85, 84},
        {75, 80, 85, 90, 95},
        {100, 100, 100, 100, 100},
        {55, 60, 65, 70, 75},
        {45, 50, 55, 60, 65}
    };

    printf("____________________________________________________________________________________________________________\n");
    printf("%-12s  %-10s  %-10s  %-10s  %-10s  %-10s  %-10s  %-10s  %-10s\n",
           "Student ID", "Quiz #1", "Quiz #2", "Quiz #3", "Quiz #4", "Quiz #5", "Highest", "Lowest", "Average");

    for (int i = 0; i < STUDENTS; i++) {
        int highest = scores[i][0], lowest = scores[i][0];
        float average = 0;

        for (int j = 0; j < COLUMN; j++) {
            if (scores[i][j] > highest) highest = scores[i][j];
            if (scores[i][j] < lowest) lowest = scores[i][j];
            average += scores[i][j];
        }
        average /= COLUMN;

        printf("  %-12d", studentID[i]);
        for (int j = 0; j < COLUMN; j++) {
            printf("  %-10d", scores[i][j]);
        }
        printf("  %-10d  %-10d%  -10.2f\n", highest, lowest, average);
    }
    printf("____________________________________________________________________________________________________________\n");
    printf("Press any key to exit...");
    getchar();
    return 0;
}