#include <stdio.h>
#include <ctype.h>
#include <string.h>

char productionSet[10][10] = {"X=TnS", "X=Rm", "T=q", "T=#", "S=p", "S=#", "R=om", "R=ST"};
int numOfProductions = 8;

void addToResultSet(char Result[], char val)
{
    int k;
    for (k = 0; Result[k] != '\0'; k++)
        if (Result[k] == val)
            return;
    Result[k] = val;
    Result[k + 1] = '\0';
}

void FIRST(char *Result, char c)
{
    int i, j, k, foundEpsilon;
    char subResult[20];
    Result[0] = '\0';

    if (!isupper(c))
    {
        addToResultSet(Result, c);
        return;
    }

    for (i = 0; i < numOfProductions; i++)
    {
        if (productionSet[i][0] == c)
        {
            if (productionSet[i][2] == '#')
            {
                addToResultSet(Result, '#');
            }
            else
            {
                j = 2;
                while (productionSet[i][j] != '\0')
                {
                    foundEpsilon = 0;
                    subResult[0] = '\0';
                    FIRST(subResult, productionSet[i][j]);
                    for (k = 0; subResult[k] != '\0'; k++)
                    {
                        if (subResult[k] == '#')
                            foundEpsilon = 1;
                        else
                            addToResultSet(Result, subResult[k]);
                    }
                    if (!foundEpsilon)
                        break;
                    j++;
                }
                if (foundEpsilon && productionSet[i][j] == '\0')
                    addToResultSet(Result, '#');
            }
        }
    }
}

void FOLLOW(char *Result, char c)
{
    int i, j, k;
    char subResult[20];

    if (c == productionSet[0][0])
        addToResultSet(Result, '$');

    for (i = 0; i < numOfProductions; i++)
    {
        for (j = 2; productionSet[i][j] != '\0'; j++)
        {
            if (productionSet[i][j] == c)
            {
                if (productionSet[i][j + 1] != '\0')
                {
                    int allEpsilon = 1;
                    for (k = j + 1; productionSet[i][k] != '\0'; k++)
                    {
                        subResult[0] = '\0';
                        FIRST(subResult, productionSet[i][k]);
                        int hasEpsilon = 0;
                        for (int m = 0; subResult[m] != '\0'; m++)
                        {
                            if (subResult[m] == '#')
                                hasEpsilon = 1;
                            else
                                addToResultSet(Result, subResult[m]);
                        }
                        if (!hasEpsilon)
                        {
                            allEpsilon = 0;
                            break;
                        }
                    }
                    if (allEpsilon && productionSet[i][0] != c)
                    {
                        subResult[0] = '\0';
                        FOLLOW(subResult, productionSet[i][0]);
                        for (k = 0; subResult[k] != '\0'; k++)
                            addToResultSet(Result, subResult[k]);
                    }
                }
                else if (productionSet[i][0] != c)
                {
                    subResult[0] = '\0';
                    FOLLOW(subResult, productionSet[i][0]);
                    for (k = 0; subResult[k] != '\0'; k++)
                        addToResultSet(Result, subResult[k]);
                }
            }
        }
    }
}

int main()
{
    int i;
    char result[20];
    char symbols[] = {'X', 'T', 'S', 'R'};

    printf("Grammar rules:\n");
    for (i = 0; i < numOfProductions; i++)
        printf("%s\n", productionSet[i]);

    printf("\nFirst Sets:\n");
    for (i = 0; i < 4; i++)
    {
        result[0] = '\0';
        FIRST(result, symbols[i]);
        printf("First(%c) = { ", symbols[i]);
        for (int j = 0; result[j] != '\0'; j++)
            printf("%c%s", result[j], result[j + 1] ? ", " : " ");
        printf("}\n");
    }

    printf("\nFollow Sets:\n");
    for (i = 0; i < 4; i++)
    {
        result[0] = '\0';
        FOLLOW(result, symbols[i]);
        printf("Follow(%c) = { ", symbols[i]);
        for (int j = 0; result[j] != '\0'; j++)
            printf("%c%s", result[j], result[j + 1] ? ", " : " ");
        printf("}\n");
    }
    return 0;
}