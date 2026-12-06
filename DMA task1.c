
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, pos;
    float *price, *temp;
    float originalTotal = 0, discountTotal = 0, finalTotal = 0;
    float discount, expensive;

    printf("Enter number of items: ");
    scanf("%d", &n);

    price = (float *)calloc(n, sizeof(float));

    if (price == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter price of item %d: ", i + 1);
        scanf("%f", price + i);
    }

    expensive = *price;

    for (i = 0; i < n; i++)
    {
        originalTotal += *(price + i);

        if (*(price + i) > expensive)
        {
            expensive = *(price + i);
        }

        if (*(price + i) > 2000)
        {
            discount = *(price + i) * 0.15;
            discountTotal += discount;
            finalTotal += *(price + i) - discount;

            printf("Discount on item %d = Rs. %.2f\n", i + 1, discount);
        }
        else
        {
            finalTotal += *(price + i);
        }
    }

    printf("\nOriginal Total = Rs. %.2f", originalTotal);
    printf("\nTotal Discount = Rs. %.2f", discountTotal);
    printf("\nFinal Payable = Rs. %.2f", finalTotal);
    printf("\nMost Expensive Item = Rs. %.2f\n", expensive);

    if (n > 1)
    {
        printf("\nEnter position of item to remove (1-%d): ", n);
        scanf("%d", &pos);

        for (i = pos - 1; i < n - 1; i++)
        {
            *(price + i) = *(price + i + 1);
        }

        temp = (float *)realloc(price, (n - 1) * sizeof(float));

        if (temp == NULL)
        {
            free(price);
            return 1;
        }

        price = temp;
        n--;

        finalTotal = 0;

        for (i = 0; i < n; i++)
        {
            if (*(price + i) > 2000)
            {
                finalTotal += *(price + i) * 0.85;
            }
            else
            {
                finalTotal += *(price + i);
            }
        }

        printf("\nUpdated Cart Prices:\n");

        for (i = 0; i < n; i++)
        {
            printf("%.2f ", *(price + i));
        }

        printf("\nUpdated Final Payable = Rs. %.2f\n", finalTotal);
    }
    else
    {
        printf("\nCannot remove item. Cart contains only one item.");
    }

    free(price);

    return 0;
}