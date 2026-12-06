#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, extra, i, j, temp;
    int *marks, *ptr;
    float sum = 0, average;
    int count = 0;

    printf("Enter initial number of applicants: ");
    scanf("%d", &n);

    marks = (int *)malloc(n * sizeof(int));

    if (marks == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter marks of applicant %d: ", i + 1);
        scanf("%d", marks + i);
    }

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (*(marks + j) < *(marks + j + 1))
            {
                temp = *(marks + j);
                *(marks + j) = *(marks + j + 1);
                *(marks + j + 1) = temp;
            }
        }
    }

    printf("\nMerit List:\n");

    for (i = 0; i < n; i++)
    {
        printf("Applicant %d: %d\n", i + 1, *(marks + i));

        sum += *(marks + i);

        if (*(marks + i) >= 70)
        {
            count++;
        }
    }

    average = sum / n;

    printf("\nAverage Score = %.2f", average);
    printf("\nApplicants scoring at least 70 = %d\n", count);

    printf("\nEnter number of additional applicants: ");
    scanf("%d", &extra);

    if (extra > 0)
    {
        ptr = (int *)realloc(marks, (n + extra) * sizeof(int));

        if (ptr == NULL)
        {
            free(marks);
            return 1;
        }

        marks = ptr;

        for (i = n; i < n + extra; i++)
        {
            printf("Enter marks of applicant %d: ", i + 1);
            scanf("%d", marks + i);
        }

        n = n + extra;

        for (i = 0; i < n - 1; i++)
        {
            for (j = 0; j < n - i - 1; j++)
            {
                if (*(marks + j) < *(marks + j + 1))
                {
                    temp = *(marks + j);
                    *(marks + j) = *(marks + j + 1);
                    *(marks + j + 1) = temp;
                }
            }
        }

        printf("\nUpdated Merit List:\n");

        for (i = 0; i < n; i++)
        {
            printf("Applicant %d: %d\n", i + 1, *(marks + i));
        }
    }

    free(marks);

    return 0;
}