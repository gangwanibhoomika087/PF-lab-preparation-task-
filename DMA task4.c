#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, count = 0;
    int removed, total = 0;
    int *stock, *temp;

    printf("Enter number of compartments: ");
    scanf("%d", &n);

    stock = (int *)malloc(n * sizeof(int));

    if (stock == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter stock quantity of compartment %d: ", i + 1);
        scanf("%d", stock + i);
    }

    for (i = 0; i < n; i++)
    {
        if (*(stock + i) != 0)
        {
            *(stock + count) = *(stock + i);
            count++;
        }
    }

    removed = n - count;

    if (count == 0)
    {
        free(stock);
        printf("\nWAREHOUSE EMPTY\n");
        printf("Removed Compartments = %d\n", removed);
        return 0;
    }

    temp = (int *)realloc(stock, count * sizeof(int));

    if (temp == NULL)
    {
        free(stock);
        return 1;
    }

    stock = temp;

    printf("\nUpdated Inventory:\n");

    for (i = 0; i < count; i++)
    {
        printf("%d ", *(stock + i));
        total += *(stock + i);
    }

    printf("\nRemoved Compartments = %d", removed);
    printf("\nTotal Remaining Stock = %d\n", total);

    free(stock);

    return 0;
}