#include <stdio.h>

struct Product
{
    int productID;
    char name[30];
    float unitPrice;
    int availableStock;
    int requestedQuantity;
    float amount;
};

struct Order
{
    int customerID;
    char customerName[50];
    struct Product products[3];
    int confirmed;
    float subtotal;
    float finalAmount;
};

int main()
{
    struct Order o[10];
    int n, i, j, valid, highest = -1;
    float revenue = 0;

    printf("Enter number of orders: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter Customer ID: ");
        scanf("%d", &o[i].customerID);

        printf("Enter Customer Name: ");
        scanf("%49s", o[i].customerName);

        o[i].subtotal = 0;
        valid = 1;

        for (j = 0; j < 3; j++)
        {
            printf("\nEnter Product ID: ");
            scanf("%d", &o[i].products[j].productID);

            printf("Enter Product Name: ");
            scanf("%29s", o[i].products[j].name);

            printf("Enter Unit Price: ");
            scanf("%f", &o[i].products[j].unitPrice);

            printf("Enter Available Stock: ");
            scanf("%d", &o[i].products[j].availableStock);

            printf("Enter Requested Quantity: ");
            scanf("%d", &o[i].products[j].requestedQuantity);

            if (o[i].products[j].requestedQuantity >
                o[i].products[j].availableStock)
            {
                valid = 0;
            }

            o[i].products[j].amount =
                o[i].products[j].unitPrice *
                o[i].products[j].requestedQuantity;

            o[i].subtotal += o[i].products[j].amount;
        }

        o[i].confirmed = valid;

        if (valid)
        {
            o[i].finalAmount = o[i].subtotal;

            if (o[i].subtotal > 10000)
                o[i].finalAmount *= 0.90;

            revenue += o[i].finalAmount;

            if (highest == -1 ||
                o[i].finalAmount > o[highest].finalAmount)
                highest = i;
        }
        else
        {
            o[i].finalAmount = 0;
        }
    }

    printf("\nOrder Results:\n");

    for (i = 0; i < n; i++)
    {
        printf("\nCustomer ID: %d\n", o[i].customerID);

        if (o[i].confirmed)
            printf("Status: CONFIRMED\n");
        else
            printf("Status: REJECTED\n");

        printf("Final Payable Amount: %.2f\n",
               o[i].finalAmount);
    }

    printf("\nTotal Revenue: %.2f\n", revenue);

    if (highest != -1)
    {
        printf("Highest Order Customer ID: %d\n",
               o[highest].customerID);

        printf("Highest Confirmed Order: %.2f\n",
               o[highest].finalAmount);
    }
    else
    {
        printf("NO CONFIRMED ORDERS\n");
    }

    return 0;
}