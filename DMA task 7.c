#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, count = 0;
    float *fare, *earnings, *selected;
    float *ptr;
    float commission, totalCommission = 0;
    float totalEarnings = 0, highest;
    float threshold;

    printf("Enter number of completed rides: ");
    scanf("%d", &n);

    fare = (float *)malloc(n * sizeof(float));

    if (fare == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter fare of ride %d: ", i + 1);
        scanf("%f", fare + i);
    }

    earnings = (float *)malloc(n * sizeof(float));

    if (earnings == NULL)
    {
        free(fare);
        return 1;
    }

    highest = 0;

    for (i = 0; i < n; i++)
    {
        commission = *(fare + i) * 0.10;

        *(earnings + i) = *(fare + i) - commission;

        totalCommission += commission;
        totalEarnings += *(earnings + i);

        if (*(earnings + i) > highest)
        {
            highest = *(earnings + i);
        }
    }

    printf("\nCompany Commission = Rs. %.2f", totalCommission);
    printf("\nTotal Driver Earnings = Rs. %.2f", totalEarnings);
    printf("\nHighest Driver Earning = Rs. %.2f\n", highest);

    printf("\nEnter minimum earning threshold: ");
    scanf("%f", &threshold);

    for (i = 0; i < n; i++)
    {
        if (*(earnings + i) >= threshold)
        {
            count++;
        }
    }

    if (count == 0)
    {
        printf("\nNO QUALIFYING RIDES\n");
    }
    else
    {
        selected = (float *)malloc(count * sizeof(float));

        if (selected == NULL)
        {
            free(fare);
            free(earnings);
            return 1;
        }

        int k = 0;

        for (i = 0; i < n; i++)
        {
            if (*(earnings + i) >= threshold)
            {
                *(selected + k) = *(earnings + i);
                k++;
            }
        }

        printf("\nSelected Ride Earnings:\n");

        for (i = 0; i < count; i++)
        {
            printf("Rs. %.2f\n", *(selected + i));
        }

        free(selected);
    }

    free(fare);
    free(earnings);

    return 0;
}