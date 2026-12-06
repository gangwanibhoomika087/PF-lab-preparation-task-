#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i;
    float *temp, *ptr;
    float highest, lowest;
    float difference, sum = 0, average;
    float newTemp;

    printf("Enter number of recorded days: ");
    scanf("%d", &n);

    temp = (float *)malloc(n * sizeof(float));

    if (temp == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter temperature of day %d: ", i + 1);
        scanf("%f", temp + i);
    }

    highest = *temp;
    lowest = *temp;

    for (i = 0; i < n; i++)
    {
        if (*(temp + i) > highest)
        {
            highest = *(temp + i);
        }

        if (*(temp + i) < lowest)
        {
            lowest = *(temp + i);
        }

        sum += *(temp + i);
    }

    printf("\nHighest Temperature = %.2f", highest);
    printf("\nLowest Temperature = %.2f\n", lowest);

    printf("\nSudden Temperature Changes:\n");

    for (i = 0; i < n - 1; i++)
    {
        difference = *(temp + i + 1) - *(temp + i);

        if (difference < 0)
        {
            difference = -difference;
        }

        if (difference > 8)
        {
            printf("Day %d to Day %d: %.2f to %.2f\n",
                   i + 1, i + 2, *(temp + i), *(temp + i + 1));
        }
    }

    printf("\nEnter temperature of additional day: ");
    scanf("%f", &newTemp);

    ptr = (float *)realloc(temp, (n + 1) * sizeof(float));

    if (ptr == NULL)
    {
        free(temp);
        return 1;
    }

    temp = ptr;

    *(temp + n) = newTemp;

    difference = *(temp + n) - *(temp + n - 1);

    if (difference < 0)
    {
        difference = -difference;
    }

    if (difference > 8)
    {
        printf("\nSudden Temperature Change Detected.\n");
    }
    else
    {
        printf("\nNo Sudden Temperature Change.\n");
    }

    sum += newTemp;

    average = sum / (n + 1);

    printf("Updated Average Temperature = %.2f\n", average);

    free(temp);

    return 0;
}