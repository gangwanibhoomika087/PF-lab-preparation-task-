#include <stdio.h>

int main()
{
    FILE *inv, *sales, *out;
    int id[50], qty[50], price[50];
    int sid, sold, n = 0, i, j;
    char name[50][50];
    int revenue = 0, lowest = 0;

    inv = fopen("inventory.txt", "r");
    sales = fopen("sales.txt", "r");
    out = fopen("updated_inventory.txt", "w");

    if (inv == NULL || sales == NULL || out == NULL)
    {
        printf("File opening error");
        return 1;
    }

    while (fscanf(inv, "%d %s %d %d",
                  &id[n], name[n], &qty[n], &price[n]) == 4)
    {
        n++;
    }

    while (fscanf(sales, "%d %d", &sid, &sold) == 2)
    {
        for (i = 0; i < n; i++)
        {
            if (id[i] == sid)
            {
                if (sold <= qty[i])
                {
                    qty[i] -= sold;
                    revenue += sold * price[i];
                }
                else
                {
                    printf("Insufficient stock for %s\n", name[i]);
                }
                break;
            }
        }
    }

    lowest = 0;

    for (i = 0; i < n; i++)
    {
        fprintf(out, "%d %s %d %d\n",
                id[i], name[i], qty[i], price[i]);

        if (qty[i] < qty[lowest])
            lowest = i;
    }

    printf("Total Sales Revenue: Rs. %d\n", revenue);
    printf("Lowest Remaining Stock: %s\n", name[lowest]);
    printf("Quantity: %d\n", qty[lowest]);

    fclose(inv);
    fclose(sales);
    fclose(out);

    return 0;
}