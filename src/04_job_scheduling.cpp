/*
Deadline-based paid task planner
Input: n; n lines: name deadline profit. n<=100; every job takes one time slot.
Method: Greedy job scheduling with selection sort: O(n^2) time, O(n) storage.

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

struct Job
{
    char name[50];
    int deadline;
    int profit;
};
Job jobs[100];
int scheduledJob[101];

int main(void)
{
    int numberOfJobs = readNumber(0, 100);
    for (int i = 0; i < numberOfJobs; i++)
    {
        if (scanf("%49s", jobs[i].name) != 1)
            return 1;
        jobs[i].deadline = readNumber(0, 1000000);
        jobs[i].profit = readNumber(0, 1000000);
    }

    /* Sort jobs from highest profit to lowest profit. */
    for (int i = 0; i < numberOfJobs - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < numberOfJobs; j++)
        {
            if (jobs[j].profit > jobs[best].profit)
                best = j;
        }
        Job temporary = jobs[i];
        jobs[i] = jobs[best];
        jobs[best] = temporary;
    }
    for (int slot = 1; slot <= numberOfJobs; slot++)
        scheduledJob[slot] = -1;

    long long totalProfit = 0;
    for (int i = 0; i < numberOfJobs; i++)
    {
        int lastSlot = jobs[i].deadline;
        if (lastSlot > numberOfJobs)
            lastSlot = numberOfJobs;

        /* Put the job as late as possible, leaving earlier slots available. */
        for (int slot = lastSlot; slot >= 1; slot--)
        {
            if (scheduledJob[slot] == -1)
            {
                scheduledJob[slot] = i;
                totalProfit += jobs[i].profit;
                break;
            }
        }
    }
    for (int slot = 1; slot <= numberOfJobs; slot++)
    {
        if (scheduledJob[slot] != -1)
            printf("Slot %d: %s\n", slot, jobs[scheduledJob[slot]].name);
    }
    printf("Total profit: %lld\n", totalProfit);
    return 0;
}
