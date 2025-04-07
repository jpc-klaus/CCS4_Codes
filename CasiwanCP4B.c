/* Summary:
    This is a basic program that uses 2d arrays to store grades. The user will be prompted for student IDs
    and their respective grades which will then be processed and the program will output a table of the
    grades, the highest and lowest grades for each student and their average.

Name: John Paul Casiwan
Date created: March 9, 2025 (Sunday)
Date finished: March 11, 2025 (Tuesday)
*/

#include <stdio.h>
#include <stdlib.h>

#define ROW 10
#define COLUMN 5

void studentIDInput(int studentID[], int students);
void scoresInput(int scores[][COLUMN], int studentID[], int students);
void highLowScores(int scores[COLUMN], int *highest, int *lowest);
float calculate(int scores[COLUMN]);
void output(int studentID[], int scores[][COLUMN], int students);

int main(void) {
    int students = 10;
    int studentID[students], scores[students][COLUMN];

    studentIDInput(studentID, students);
    scoresInput(scores, studentID, students);
    output(studentID, scores, students);

    return 0;
}

void studentIDInput(int studentID[], int students) {
    int id, duplicate = 0;
    
    for (int i = 0; i < students; i++) {
        while (1) {
            duplicate = 0;
            printf("Enter 4 digit code for student ID #%d: ", i + 1);
            scanf("%d", &id);

            if (id < 1000 || id > 9999) {
                printf("Error. Student ID must be a 4-digit number.\n");
                continue;
            }
            for (int j = 0; j < i; j++) {
                if (studentID[j] == id) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate) {
                printf("Error. Student ID **%d already exists. Please input a different ID.\n", id);
            } else {
                studentID[i] = id;
                break;
            }
        }
    }
    system("clear");
    //system("cls");
}

void scoresInput(int scores[][COLUMN], int studentID[], int students) {
    int score;

    for (int i = 0; i < students; i++) {
        printf("____________________________________________________\n");
        printf("Enter scores for student ID: %d\n", studentID[i]);

        for (int j = 0; j < COLUMN; j++) {
            while (1) {
                printf("Quiz #%d: ", j + 1);
                scanf("%d", &score);
                if (score >= 0 && score <= 100) {
                    scores[i][j] = score;
                    break;
                } else {
                    printf("Error. Score must be between 0 and 100.\n");
                }
            }
        }
        system("clear");
        //system("cls");
    }
}

float calculate(int scores[COLUMN]) {
    int sum = 0;
    float average;
    
    for (int j = 0; j < COLUMN; j++) {
        sum += scores[j];
    }

    average = (float)sum / COLUMN;
    return average;
}

void highLowScores(int scores[COLUMN], int *highest, int *lowest) {
    *highest = scores[0];
    *lowest = scores[0];

    for (int j = 1; j < COLUMN; j++) {
        if (scores[j] > *highest) {
            *highest = scores[j];
        }
        if (scores[j] < *lowest) {
            *lowest = scores[j];
        }
    }
}

void output(int studentID[], int scores[][COLUMN], int students) {
    int highest, lowest;
    float average;

    printf("____________________________________________________________________________________________________________\n");
    printf("%-12s  %-10s  %-10s  %-10s  %-10s  %-10s  %-10s  %-10s  %-10s\n",
           "Student ID", "Quiz #1", "Quiz #2", "Quiz #3", "Quiz #4", "Quiz #5", "Highest", "Lowest", "Average");

    for (int i = 0; i < students; i++) {
        highLowScores(scores[i], &highest, &lowest);
        average = calculate(scores[i]);

        printf("   %-12d", studentID[i]);
        for (int j = 0; j < COLUMN; j++) {
            printf("  %-10d", scores[i][j]);
            }
        printf("  %-9d  %-10d %-7.2f\n", highest, lowest, average);
        }
1
    printf("____________________________________________________________________________________________________________\n");
    printf("Press any key to exit...");
    getchar();
    while (getchar() != '\n');
}