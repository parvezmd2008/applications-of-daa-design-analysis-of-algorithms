/*
Find the largest fully compatible team
Input: n m (n<=25); m undirected compatibility edges u v.
Method: Exact include/exclude backtracking with a size bound: O(n 2^n) time upper bound, O(n^2)
storage.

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

int numberOfPeople;
int compatible[25][25];
int currentTeam[25], bestTeam[25];
int currentSize = 0, bestSize = 0;

int canJoinTeam(int person)
{
    for (int i = 0; i < currentSize; i++)
    {
        if (!compatible[person][currentTeam[i]])
            return 0;
    }
    return 1;
}

void chooseTeam(int person)
{
    if (currentSize > bestSize)
    {
        bestSize = currentSize;
        for (int i = 0; i < bestSize; i++)
            bestTeam[i] = currentTeam[i];
    }
    if (person == numberOfPeople)
        return;
    /* Even taking everyone left cannot improve the answer: prune this branch. */
    if (currentSize + numberOfPeople - person <= bestSize)
        return;

    if (canJoinTeam(person))
    {
        currentTeam[currentSize++] = person;
        chooseTeam(person + 1);
        currentSize--;
    }
    chooseTeam(person + 1); /* Also try leaving this person out. */
}

int main(void)
{
    numberOfPeople = readNumber(0, 25);
    int numberOfEdges = readNumber(0, 1000);
    for (int edge = 0; edge < numberOfEdges; edge++)
    {
        int first = readNumber(0, numberOfPeople - 1);
        int second = readNumber(0, numberOfPeople - 1);
        if (first == second)
        {
            fprintf(stderr, "Self-loops are not supported.\n");
            return 1;
        }
        compatible[first][second] = compatible[second][first] = 1;
    }
    chooseTeam(0);
    printf("Maximum clique size: %d\nTeam:", bestSize);
    for (int i = 0; i < bestSize; i++)
        printf(" %d", bestTeam[i]);
    printf("\n");
    return 0;
}
