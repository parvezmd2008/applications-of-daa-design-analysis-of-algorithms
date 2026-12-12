/*
Delivery routing using least-cost branch and bound
Input: n (2..10); n x n directed nonnegative cost matrix, -1 for missing edges. Depot is 0.
Method: LC branch and bound; factorial search in the worst case. Selecting a live state scans the
waiting array.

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

const long long INFINITY_COST = 1000000000000000LL;
const int MAX_CITIES = 10;
const int MAX_WAITING = 100000;
struct State
{
    int route[MAX_CITIES];
    int length;
    int visited[MAX_CITIES];
    long long costSoFar;
    long long estimate;
};
int numberOfCities, waitingCount = 0;
long long travelCost[MAX_CITIES][MAX_CITIES];
State waiting[MAX_WAITING];

/* A completion must leave the current last city and each unvisited city.
   Add their cheapest allowed outgoing edges. Ignoring subtours and repeated
   destinations makes this a lower bound, not necessarily a valid tour. */
long long lowerBound(State state)
{
    int last = state.route[state.length - 1];
    if (state.length == numberOfCities)
    {
        if (travelCost[last][0] == INFINITY_COST)
            return INFINITY_COST;
        return state.costSoFar + travelCost[last][0];
    }
    long long estimate = state.costSoFar;
    long long cheapest = INFINITY_COST;
    for (int city = 1; city < numberOfCities; city++)
    {
        if (!state.visited[city] && travelCost[last][city] < cheapest)
            cheapest = travelCost[last][city];
    }
    if (cheapest == INFINITY_COST)
        return INFINITY_COST;
    estimate += cheapest;

    for (int city = 1; city < numberOfCities; city++)
    {
        if (!state.visited[city])
        {
            cheapest = travelCost[city][0];
            for (int next = 1; next < numberOfCities; next++)
            {
                if (next != city && !state.visited[next] && travelCost[city][next] < cheapest)
                {
                    cheapest = travelCost[city][next];
                }
            }
            if (cheapest == INFINITY_COST)
                return INFINITY_COST;
            estimate += cheapest;
        }
    }
    return estimate;
}

void addWaitingState(State state)
{
    if (waitingCount == MAX_WAITING)
    {
        fprintf(stderr,
                "Live-state limit reached. Try fewer cities; no optimality claim is made.\n");
        exit(1);
    }
    waiting[waitingCount++] = state;
}

/* LC means least cost: choose the smallest lower bound.
   Scanning an array is longer-running, but simpler than a heap. */
State removeLeastCostState(void)
{
    int best = 0;
    for (int i = 1; i < waitingCount; i++)
    {
        if (waiting[i].estimate < waiting[best].estimate)
            best = i;
    }
    State answer = waiting[best];
    waitingCount--;
    waiting[best] = waiting[waitingCount];
    return answer;
}

int main(void)
{
    numberOfCities = readNumber(2, MAX_CITIES);
    for (int i = 0; i < numberOfCities; i++)
    {
        for (int j = 0; j < numberOfCities; j++)
        {
            int cost = readNumber(-1, 1000000);
            if (i == j)
                travelCost[i][j] = 0;
            else if (cost == -1)
                travelCost[i][j] = INFINITY_COST;
            else
                travelCost[i][j] = cost;
        }
    }
    State start = {};
    start.route[0] = 0;
    start.length = 1;
    start.visited[0] = 1;
    start.estimate = lowerBound(start);
    addWaitingState(start);

    long long bestCost = INFINITY_COST, expanded = 0;
    int bestRoute[MAX_CITIES];
    while (waitingCount > 0)
    {
        State current = removeLeastCostState();
        if (current.estimate >= bestCost)
            continue;
        expanded++;

        if (current.length == numberOfCities)
        {
            bestCost = current.estimate;
            for (int i = 0; i < numberOfCities; i++)
                bestRoute[i] = current.route[i];
            continue;
        }
        int last = current.route[current.length - 1];
        for (int next = 1; next < numberOfCities; next++)
        {
            if (!current.visited[next] && travelCost[last][next] < INFINITY_COST)
            {
                State child = current;
                child.route[child.length] = next;
                child.length++;
                child.visited[next] = 1;
                child.costSoFar += travelCost[last][next];
                child.estimate = lowerBound(child);
                if (child.estimate < bestCost)
                    addWaitingState(child);
            }
        }
    }
    if (bestCost == INFINITY_COST)
    {
        printf("No tour exists.\n");
        return 0;
    }
    printf("Minimum tour cost: %lld\nRoute:", bestCost);
    for (int i = 0; i < numberOfCities; i++)
        printf(" %d", bestRoute[i]);
    printf(" 0\nExpanded states: %lld\n", expanded);
    return 0;
}
