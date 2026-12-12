/*
Small delivery tour optimizer
Input: n (2..15); n x n directed cost matrix. Use -1 for missing edges. Depot is city 0.
Method: Memoized subset DP: O(n^2 2^n) time, O(n 2^n) space.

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
int numberOfCities;
long long travelCost[15][15];
long long rememberedCost[32768][15];
int nextCity[32768][15];

/* A bit mask records which cities have already been visited.
   Example: binary 0101 means cities 0 and 2 have been visited.
   (1 << city) makes the bit for that city.
   mask & bit checks a bit; mask | bit includes it. */
long long findBestTour(int currentCity, int visitedMask)
{
    int allVisited = (1 << numberOfCities) - 1;
    if (visitedMask == allVisited)
        return travelCost[currentCity][0];

    if (rememberedCost[visitedMask][currentCity] != -1)
    {
        return rememberedCost[visitedMask][currentCity];
    }

    long long best = INFINITY_COST;
    for (int city = 1; city < numberOfCities; city++)
    {
        int cityBit = 1 << city;
        if ((visitedMask & cityBit) == 0 && travelCost[currentCity][city] < INFINITY_COST)
        {
            long long remainingCost = findBestTour(city, visitedMask | cityBit);
            if (remainingCost < INFINITY_COST)
            {
                long long candidate = travelCost[currentCity][city] + remainingCost;
                if (candidate < best)
                {
                    best = candidate;
                    nextCity[visitedMask][currentCity] = city;
                }
            }
        }
    }
    rememberedCost[visitedMask][currentCity] = best;
    return best;
}

int main(void)
{
    numberOfCities = readNumber(2, 15);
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
    int numberOfMasks = 1 << numberOfCities;
    for (int mask = 0; mask < numberOfMasks; mask++)
    {
        for (int city = 0; city < numberOfCities; city++)
        {
            rememberedCost[mask][city] = -1;
            nextCity[mask][city] = -1;
        }
    }

    long long answer = findBestTour(0, 1);
    if (answer == INFINITY_COST)
    {
        printf("No tour exists.\n");
        return 0;
    }
    printf("Minimum tour cost: %lld\nRoute: 0", answer);
    int current = 0, mask = 1;
    while (mask != numberOfMasks - 1)
    {
        int next = nextCity[mask][current];
        printf(" %d", next);
        mask = mask | (1 << next);
        current = next;
    }
    printf(" 0\n");
    return 0;
}
