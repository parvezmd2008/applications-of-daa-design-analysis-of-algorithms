/*
Sensor range monitor
Input: n (1..1000), then n integer sensor readings.
Method: Divide and conquer: O(n) time, O(log n) recursion stack.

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

int readings[1000];

/* Split the readings into two halves, solve both, and combine the answers. */
void findMinimumMaximum(int first, int last, int *minimum, int *maximum)
{
    if (first == last)
    {
        *minimum = readings[first];
        *maximum = readings[first];
        return;
    }

    int middle = (first + last) / 2;
    int leftMinimum, leftMaximum, rightMinimum, rightMaximum;

    findMinimumMaximum(first, middle, &leftMinimum, &leftMaximum);
    findMinimumMaximum(middle + 1, last, &rightMinimum, &rightMaximum);

    if (leftMinimum < rightMinimum)
        *minimum = leftMinimum;
    else
        *minimum = rightMinimum;

    if (leftMaximum > rightMaximum)
        *maximum = leftMaximum;
    else
        *maximum = rightMaximum;
}

int main(void)
{
    int numberOfReadings = readNumber(1, 1000);
    for (int i = 0; i < numberOfReadings; i++)
    {
        readings[i] = readNumber(-1000000000, 1000000000);
    }

    int minimum, maximum;
    findMinimumMaximum(0, numberOfReadings - 1, &minimum, &maximum);
    printf("Minimum: %d\nMaximum: %d\n", minimum, maximum);
    return 0;
}
