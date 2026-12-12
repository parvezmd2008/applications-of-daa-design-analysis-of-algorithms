/*
Nonattacking placement puzzle
Input: Board size n (1..12). Enter 8 for the syllabus 8-Queens problem.
Method: Backtracking with a simple earlier-row safety scan; exponential search, O(n) auxiliary
space.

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

int boardSize;
int queenColumn[12], firstSolution[12];
long long solutionCount = 0;

/* Check only earlier rows: they are the rows where queens already exist. */
int isSafe(int row, int column)
{
    for (int previousRow = 0; previousRow < row; previousRow++)
    {
        int previousColumn = queenColumn[previousRow];
        if (previousColumn == column)
            return 0;
        int rowDifference = row - previousRow;
        int columnDifference = abs(column - previousColumn);
        if (rowDifference == columnDifference)
            return 0;
    }
    return 1;
}

void placeQueen(int row)
{
    if (row == boardSize)
    {
        solutionCount++;
        if (solutionCount == 1)
        {
            for (int i = 0; i < boardSize; i++)
                firstSolution[i] = queenColumn[i];
        }
        return;
    }
    for (int column = 0; column < boardSize; column++)
    {
        if (isSafe(row, column))
        {
            queenColumn[row] = column;
            placeQueen(row + 1);
            /* Returning here lets the loop try the next column: backtracking. */
        }
    }
}

int main(void)
{
    boardSize = readNumber(1, 12);
    placeQueen(0);
    printf("Solutions: %lld\n", solutionCount);
    if (solutionCount > 0)
    {
        printf("First placement (row -> column):");
        for (int row = 0; row < boardSize; row++)
            printf(" %d", firstSolution[row]);
        printf("\n");
        for (int row = 0; row < boardSize; row++)
        {
            for (int column = 0; column < boardSize; column++)
            {
                if (firstSolution[row] == column)
                    printf("Q ");
                else
                    printf(". ");
            }
            printf("\n");
        }
    }
    return 0;
}
