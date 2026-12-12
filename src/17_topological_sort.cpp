/*
Dependency-aware build planner
Input: n m (n<=100); m directed edges prerequisite dependent.
Method: DFS topological sorting with an adjacency matrix: O(V^2 + E) time, O(V^2) space.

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

int numberOfTasks;
int dependency[100][100];
int state[100], finishOrder[100], finishCount = 0;

/* state 0 = unvisited; 1 = currently exploring; 2 = completely finished. */
int visitTask(int task)
{
    state[task] = 1;
    for (int next = 0; next < numberOfTasks; next++)
    {
        if (dependency[task][next])
        {
            if (state[next] == 1)
                return 0; /* Edge back to an active task: cycle. */
            if (state[next] == 0 && !visitTask(next))
                return 0;
        }
    }
    state[task] = 2;
    finishOrder[finishCount++] = task;
    return 1;
}

int main(void)
{
    numberOfTasks = readNumber(1, 100);
    int numberOfDependencies = readNumber(0, 10000);
    for (int i = 0; i < numberOfDependencies; i++)
    {
        int prerequisite = readNumber(0, numberOfTasks - 1);
        int dependent = readNumber(0, numberOfTasks - 1);
        dependency[prerequisite][dependent] = 1;
    }
    for (int task = 0; task < numberOfTasks; task++)
    {
        if (state[task] == 0 && !visitTask(task))
        {
            printf("Dependency cycle detected; no valid build order.\n");
            return 0;
        }
    }
    printf("Build order:");
    for (int i = finishCount - 1; i >= 0; i--)
        printf(" %d", finishOrder[i]);
    printf("\n");
    return 0;
}
