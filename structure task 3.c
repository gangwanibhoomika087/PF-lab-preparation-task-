#include <stdio.h>

struct Ticket
{
    int ticketNumber;
    char classType[20];
    float baseFare;
};

struct Baggage
{
    int numberOfBags;
    int totalWeight;
};

struct Passenger
{
    char name[50];
    struct Ticket ticket;
    struct Baggage baggage;
    int allowance;
    int excessWeight;
    float extraCharges;
    float finalAmount;
};

int main()
{
    struct Passenger p[20];
    int n, i, highest = -1;
    float totalRevenue = 0;

    printf("Enter number of passengers: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter Passenger Name: ");
        scanf("%49s", p[i].name);

        printf("Enter Ticket Number: ");
        scanf("%d", &p[i].ticket.ticketNumber);

        printf("Enter Class (Economy/Business/First): ");
        scanf("%19s", p[i].ticket.classType);

        printf("Enter Base Fare: ");
        scanf("%f", &p[i].ticket.baseFare);

        printf("Enter Number of Bags: ");
        scanf("%d", &p[i].baggage.numberOfBags);

        printf("Enter Total Baggage Weight: ");
        scanf("%d", &p[i].baggage.totalWeight);

        if (p[i].ticket.classType[0] == 'E' ||
            p[i].ticket.classType[0] == 'e')
            p[i].allowance = 20;
        else if (p[i].ticket.classType[0] == 'B' ||
                 p[i].ticket.classType[0] == 'b')
            p[i].allowance = 30;
        else
            p[i].allowance = 40;

        p[i].excessWeight =
            p[i].baggage.totalWeight - p[i].allowance;

        if (p[i].excessWeight < 0)
            p[i].excessWeight = 0;

        p[i].extraCharges = p[i].excessWeight * 1500;

        p[i].finalAmount =
            p[i].ticket.baseFare + p[i].extraCharges;

        totalRevenue += p[i].extraCharges;

        if (highest == -1 ||
            p[i].excessWeight > p[highest].excessWeight)
            highest = i;
    }

    printf("\nPassenger Results:\n");

    for (i = 0; i < n; i++)
    {
        printf("\nTicket Number: %d\n",
               p[i].ticket.ticketNumber);

        printf("Baggage Weight: %d kg\n",
               p[i].baggage.totalWeight);

        printf("Excess Charges: %.2f\n",
               p[i].extraCharges);

        printf("Final Payable Amount: %.2f\n",
               p[i].finalAmount);
    }

    if (p[highest].excessWeight == 0)
        printf("\nNO EXCESS BAGGAGE\n");
    else
        printf("\nHighest Excess Passenger: %s\n",
               p[highest].name);

    printf("Total Additional Baggage Revenue: %.2f\n",
           totalRevenue);

    return 0;
}