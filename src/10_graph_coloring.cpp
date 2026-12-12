/*
Conflict-free exam slot assignment
Input: n m slots (n<=20); m undirected exam-conflict edges u v.
Method: Graph-coloring backtracking: O(n k^n) conservative time bound, O(n^2) graph storage.

This is a standalone, beginner-style C++ program.
It deliberately uses C-style input/output, arrays, and ordinary functions.
*/

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Read one integer and check its allowed range. */
int readNumber(int minimum, int maximum)
{
    int number;
    if (scanf("%d", &number) != 1 || number < minimum || number > maximum)
    {
        fprintf(stderr, "Invalid input. Expected an integer from %d to %d.\n", minimum, maximum);
        exit(1);
    }
    return number;
}

int numberOfExams, numberOfSlots;
int conflict[20][20], examSlot[20];

int canUseSlot(int exam, int slot)
{
    for (int other = 0; other < numberOfExams; other++)
    {
        if (conflict[exam][other] && examSlot[other] == slot)
            return 0;
    }
    return 1;
}

int assignExam(int exam)
{
    if (exam == numberOfExams)
        return 1;
    for (int slot = 1; slot <= numberOfSlots; slot++)
    {
        if (canUseSlot(exam, slot))
        {
            examSlot[exam] = slot;
            if (assignExam(exam + 1))
                return 1;
            examSlot[exam] = 0; /* Undo the choice when it leads to a dead end. */
        }
    }
    return 0;
}

int main(void)
{
    numberOfExams = readNumber(1, 20);
    int numberOfConflicts = readNumber(0, 1000);
    numberOfSlots = readNumber(1, 20);
    for (int i = 0; i < numberOfConflicts; i++)
    {
        int first = readNumber(0, numberOfExams - 1);
        int second = readNumber(0, numberOfExams - 1);
        if (first == second)
        {
            fprintf(stderr, "An exam cannot conflict with itself.\n");
            return 1;
        }
        conflict[first][second] = conflict[second][first] = 1;
    }
    if (!assignExam(0))
    {
        printf("No schedule exists with %d slots.\n", numberOfSlots);
        return 0;
    }
    for (int exam = 0; exam < numberOfExams; exam++)
        printf("Exam %d: slot %d\n", exam, examSlot[exam]);
    return 0;
}
