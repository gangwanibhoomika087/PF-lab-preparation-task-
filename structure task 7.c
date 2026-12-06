#include <stdio.h>

struct FoodItem
{
    char itemName[30];
    int quantity;
    float unitPrice;
    float amount;
};

struct Order
{
    int orderID;
    char customerName[50];
    struct FoodItem items[3];
    float subtotal;
    float serviceCharge;
    float discount;
    float finalBill;
};

int main()
{
    struct Order o[20];

    int n, i, j, highest = 0;

    float revenue = 0;
    float totalDiscount = 0;

    printf("Enter number of orders: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter Order ID: ");
        scanf("%d", &o[i].orderID);

        printf("Enter Customer Name: ");
        scanf("%49s", o[i].customerName);

        o[i].subtotal = 0;

        for (j = 0; j < 3; j++)
        {
            printf("\nEnter Item Name: ");
            scanf("%29s", o[i].items[j].itemName);

            printf("Enter Quantity: ");
            scanf("%d", &o[i].items[j].quantity);

            printf("Enter Unit Price: ");
            scanf("%f", &o[i].items[j].unitPrice);

            o[i].items[j].amount =
                o[i].items[j].quantity *
                o[i].items[j].unitPrice;

            o[i].subtotal += o[i].items[j].amount;
        }

        o[i].serviceCharge = o[i].subtotal * 0.05;

        if (o[i].subtotal > 5000)
            o[i].discount = o[i].subtotal * 0.10;
        else
            o[i].discount = 0;

        o[i].finalBill =
            o[i].subtotal +
            o[i].serviceCharge -
            o[i].discount;

        revenue += o[i].finalBill;

        totalDiscount += o[i].discount;

        if (o[i].finalBill > o[highest].finalBill)
            highest = i;
    }

    printf("\nRestaurant Receipts:\n");

    for (i = 0; i < n; i++)
    {
        printf("\nOrder ID: %d\n", o[i].orderID);

        printf("Customer: %s\n", o[i].customerName);

        for (j = 0; j < 3; j++)
        {
            printf("%s: %.2f\n",
                   o[i].items[j].itemName,
                   o[i].items[j].amount);
        }

        printf("Subtotal: %.2f\n", o[i].subtotal);

        printf("Service Charge: %.2f\n",
               o[i].serviceCharge);

        printf("Discount: %.2f\n", o[i].discount);

        printf("Final Bill: %.2f\n", o[i].finalBill);
    }

    printf("\nHighest Order: %d\n", o[highest].orderID);

    printf("Highest Final Bill: %.2f\n",
           o[highest].finalBill);

    printf("Total Restaurant Revenue: %.2f\n", revenue);

    printf("Total Discounts: %.2f\n", totalDiscount);

    return 0;
}