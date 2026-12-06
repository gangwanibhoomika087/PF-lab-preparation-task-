#include <stdio.h>

int main()
{
    FILE *fp, *out;
    int n, id, quantity, price;
    int totalOrders = 0, revenue = 0;
    int amount, highest = 0, highID = 0;
    char item[50];

    fp = fopen("orders.txt", "a");

    if (fp == NULL)
    {
        printf("File opening error");
        return 1;
    }

    printf("Enter number of new orders: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++)
    {
        printf("Enter Order ID, Item Name, Quantity, Unit Price: ");
        scanf("%d %s %d %d",
              &id, item, &quantity, &price);

        fprintf(fp, "%d %s %d %d\n",
                id, item, quantity, price);
    }

    fclose(fp);

    fp = fopen("orders.txt", "r");
    out = fopen("daily_sales.txt", "w");

    if (fp == NULL || out == NULL)
    {
        printf("File opening error");
        return 1;
    }

    while (fscanf(fp, "%d %s %d %d",
                  &id, item, &quantity, &price) == 4)
    {
        amount = quantity * price;

        fprintf(out, "%d %s %d\n",
                id, item, amount);

        totalOrders++;
        revenue += amount;

        if (amount > highest)
        {
            highest = amount;
            highID = id;
        }
    }

    printf("Total Orders: %d\n", totalOrders);
    printf("Total Daily Revenue: Rs. %d\n", revenue);

    if (totalOrders > 0)
    {
        printf("Average Order Value: Rs. %.2f\n",
               (float)revenue / totalOrders);
    }

    printf("Order ID with Highest Bill: %d\n", highID);
    printf("Highest Bill Amount: Rs. %d\n", highest);

    fclose(fp);
    fclose(out);

    return 0;
}