/*
Document revision similarity
Input: Two complete lines, including spaces, each at most 1000 bytes.
Method: LCS dynamic programming: O(nm) time and space.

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

char firstText[1002], secondText[1002];
int commonLength[1001][1001];

int readTextLine(char text[])
{
    if (fgets(text, 1002, stdin) == NULL)
        return 0;
    int length = (int)strlen(text);
    if (length > 0 && text[length - 1] == '\n')
        text[--length] = '\0';
    if (length > 0 && text[length - 1] == '\r')
        text[--length] = '\0';
    if (length > 1000)
        return 0;
    return 1;
}

int main(void)
{
    if (!readTextLine(firstText) || !readTextLine(secondText))
    {
        fprintf(stderr, "Expected two lines, each at most 1000 bytes.\n");
        return 1;
    }
    int firstLength = (int)strlen(firstText);
    int secondLength = (int)strlen(secondText);

    /* Row i and column j compare prefixes of lengths i and j. */
    for (int i = 1; i <= firstLength; i++)
    {
        for (int j = 1; j <= secondLength; j++)
        {
            if (firstText[i - 1] == secondText[j - 1])
            {
                commonLength[i][j] = 1 + commonLength[i - 1][j - 1];
            }
            else if (commonLength[i - 1][j] > commonLength[i][j - 1])
            {
                commonLength[i][j] = commonLength[i - 1][j];
            }
            else
            {
                commonLength[i][j] = commonLength[i][j - 1];
            }
        }
    }

    char reversedAnswer[1001];
    int answerLength = 0;
    int i = firstLength, j = secondLength;
    while (i > 0 && j > 0)
    {
        if (firstText[i - 1] == secondText[j - 1])
        {
            reversedAnswer[answerLength++] = firstText[i - 1];
            i--;
            j--;
        }
        else if (commonLength[i - 1][j] >= commonLength[i][j - 1])
        {
            i--;
        }
        else
        {
            j--;
        }
    }
    printf("LCS length: %d\nCommon subsequence: ", answerLength);
    for (int k = answerLength - 1; k >= 0; k--)
        putchar(reversedAnswer[k]);
    printf("\n");
    return 0;
}
