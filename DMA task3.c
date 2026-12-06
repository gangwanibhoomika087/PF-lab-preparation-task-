#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, suspiciousCount = 0;
    int total = 0, highest;
    int *attempts, *suspicious;

    printf("Enter total number of employees: ");
    scanf("%d", &n);

    attempts = (int *)malloc(n * sizeof(int));

    if (attempts == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter failed login attempts of employee %d: ", i + 1);
        scanf("%d", attempts + i);
    }

    highest = *attempts;

    for (i = 0; i < n; i++)
    {
        total += *(attempts + i);

        if (*(attempts + i) > highest)
        {
            highest = *(attempts + i);
        }

        if (*(attempts + i) > 5)
        {
            suspiciousCount++;
        }
    }

    printf("\nSuspicious Employees:\n");

    if (suspiciousCount == 0)
    {
        printf("No suspicious employees found.\n");
    }
    else
    {
        suspicious = (int *)malloc(suspiciousCount * sizeof(int));

        if (suspicious == NULL)
        {
            free(attempts);
            return 1;
        }

        int k = 0;

        for (i = 0; i < n; i++)
        {
            if (*(attempts + i) > 5)
            {
                *(suspicious + k) = i + 1;
                k++;

                printf("Employee %d\n", i + 1);
            }
        }

        printf("\nSuspicious Employee Numbers List:\n");

        for (i = 0; i < suspiciousCount; i++)
        {
            printf("%d ", *(suspicious + i));
        }

        free(suspicious);
    }

    printf("\nTotal Failed Attempts = %d", total);
    printf("\nHighest Failed Attempts = %d\n", highest);

    free(attempts);

    return 0;
}