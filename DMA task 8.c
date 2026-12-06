#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, extra, i;
    int *members, *packages;
    int *ptr1, *ptr2;
    int total = 0;

    printf("Enter number of registered families: ");
    scanf("%d", &n);

    members = (int *)malloc(n * sizeof(int));

    if (members == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    packages = (int *)malloc(n * sizeof(int));

    if (packages == NULL)
    {
        free(members);
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter members in family %d: ", i + 1);
        scanf("%d", members + i);
    }

    for (i = 0; i < n; i++)
    {
        if (*(members + i) >= 1 && *(members + i) <= 3)
        {
            *(packages + i) = 2;
        }
        else if (*(members + i) >= 4 && *(members + i) <= 6)
        {
            *(packages + i) = 4;
        }
        else
        {
            *(packages + i) = 6;
        }

        total += *(packages + i);
    }

    printf("\nInitial Total Required Packages = %d\n", total);

    printf("\nEnter number of new registered families: ");
    scanf("%d", &extra);

    if (extra > 0)
    {
        ptr1 = (int *)realloc(members, (n + extra) * sizeof(int));

        if (ptr1 == NULL)
        {
            free(members);
            free(packages);
            return 1;
        }

        members = ptr1;

        ptr2 = (int *)realloc(packages, (n + extra) * sizeof(int));

        if (ptr2 == NULL)
        {
            free(members);
            free(packages);
            return 1;
        }

        packages = ptr2;

        for (i = n; i < n + extra; i++)
        {
            printf("Enter members in family %d: ", i + 1);
            scanf("%d", members + i);
        }

        for (i = n; i < n + extra; i++)
        {
            if (*(members + i) >= 1 && *(members + i) <= 3)
            {
                *(packages + i) = 2;
            }
            else if (*(members + i) >= 4 && *(members + i) <= 6)
            {
                *(packages + i) = 4;
            }
            else
            {
                *(packages + i) = 6;
            }

            total += *(packages + i);
        }

        n = n + extra;
    }

    printf("\nUpdated Family Package Requirements:\n");

    for (i = 0; i < n; i++)
    {
        printf("Family %d: %d packages\n", i + 1, *(packages + i));
    }

    printf("\nUpdated Total Required Packages = %d\n", total);

    free(members);
    free(packages);

    return 0;
}