#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i;
    int *score;
    float *normalized;
    int highest = 0, count = 0;
    float sum = 0, average;

    printf("Enter number of students: ");
    scanf("%d", &n);

    score = (int *)malloc(n * sizeof(int));

    if (score == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter raw score of student %d: ", i + 1);
        scanf("%d", score + i);
    }

    highest = *score;

    for (i = 0; i < n; i++)
    {
        if (*(score + i) > highest)
        {
            highest = *(score + i);
        }
    }

    normalized = (float *)malloc(n * sizeof(float));

    if (normalized == NULL)
    {
        free(score);
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        if (highest == 0)
        {
            *(normalized + i) = 0;
        }
        else
        {
            *(normalized + i) =
                ((float)*(score + i) / highest) * 100;
        }

        printf("\nStudent %d", i + 1);
        printf("\nRaw Score = %d", *(score + i));
        printf("\nNormalized Score = %.2f\n", *(normalized + i));

        sum += *(normalized + i);

        if (*(normalized + i) >= 60)
        {
            count++;
        }
    }

    average = sum / n;

    printf("\nStudents with normalized score at least 60 = %d", count);
    printf("\nAverage Normalized Score = %.2f\n", average);

    free(score);
    free(normalized);

    return 0;
}