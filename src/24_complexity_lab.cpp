/*
Search performance and time-space trade-off lab
Input: n target, followed by n integer values. n<=2000.
Method: Linear search O(n); selection-sort preprocessing O(n^2); binary lookup O(log n).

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

int original[2000], sorted[2000];

int main(void)
{
    int numberOfValues = readNumber(1, 2000);
    int target = readNumber(-1000000000, 1000000000);
    for (int i = 0; i < numberOfValues; i++)
    {
        original[i] = readNumber(-1000000000, 1000000000);
        sorted[i] = original[i];
    }

    /* Linear search: examine the original array from left to right. */
    int linearIndex = -1, linearProbes = 0;
    for (int i = 0; i < numberOfValues; i++)
    {
        linearProbes++;
        if (original[i] == target)
        {
            linearIndex = i;
            break;
        }
    }

    /* Selection sort prepares a separate array for repeated binary searches. */
    long long sortingComparisons = 0;
    for (int i = 0; i < numberOfValues - 1; i++)
    {
        int smallest = i;
        for (int j = i + 1; j < numberOfValues; j++)
        {
            sortingComparisons++;
            if (sorted[j] < sorted[smallest])
                smallest = j;
        }
        int temporary = sorted[i];
        sorted[i] = sorted[smallest];
        sorted[smallest] = temporary;
    }

    /* Binary lower_bound: find the first sorted position with value >= target. */
    int low = 0, high = numberOfValues, binaryProbes = 0;
    while (low < high)
    {
        int middle = low + (high - low) / 2;
        binaryProbes++;
        if (sorted[middle] < target)
            low = middle + 1;
        else
            high = middle;
    }
    int binaryIndex = -1;
    if (low < numberOfValues && sorted[low] == target)
        binaryIndex = low;

    printf("Linear search original index: %d\nLinear element probes: %d\n", linearIndex,
           linearProbes);
    printf("Binary lower_bound iterations: %d\nBinary sorted index: %d\n", binaryProbes,
           binaryIndex);
    printf("Selection-sort comparisons: %lld\n", sortingComparisons);
    printf("Linear best case: 1 probe; worst case: %d probes.\n", numberOfValues);
    printf("Uniform successful-position expected probes: %.1f.\n", (numberOfValues + 1) / 2.0);
    printf("This simple selection sort takes O(n^2) preprocessing time.\n");
    printf("The sorted copy uses O(n) extra space; each binary lookup takes O(log n).\n");
    printf("Probe counts measure algorithm work, not elapsed time.\n");
    return 0;
}
