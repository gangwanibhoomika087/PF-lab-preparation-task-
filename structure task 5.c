#include <stdio.h>

struct Date
{
    int day;
    int month;
    int year;
};

struct Medicine
{
    int medicineID;
    char name[50];
    int quantity;
    float unitPrice;
    struct Date manufacturingDate;
    struct Date expiryDate;
    int status;
    float stockValue;
};

int compareDate(struct Date a, struct Date b)
{
    if (a.year != b.year)
        return a.year - b.year;

    if (a.month != b.month)
        return a.month - b.month;

    return a.day - b.day;
}

int main()
{
    struct Medicine m[20];
    struct Date current = {15, 12, 2026};
    struct Date limit = {14, 1, 2027};

    int n, i, expiredCount = 0;
    int soonCount = 0, highest = -1;

    float expiredValue = 0;

    printf("Enter number of medicines: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter Medicine ID: ");
        scanf("%d", &m[i].medicineID);

        printf("Enter Medicine Name: ");
        scanf("%49s", m[i].name);

        printf("Enter Quantity: ");
        scanf("%d", &m[i].quantity);

        printf("Enter Unit Price: ");
        scanf("%f", &m[i].unitPrice);

        printf("Enter Manufacturing Date (DD MM YYYY): ");
        scanf("%d %d %d",
              &m[i].manufacturingDate.day,
              &m[i].manufacturingDate.month,
              &m[i].manufacturingDate.year);

        printf("Enter Expiry Date (DD MM YYYY): ");
        scanf("%d %d %d",
              &m[i].expiryDate.day,
              &m[i].expiryDate.month,
              &m[i].expiryDate.year);

        m[i].stockValue =
            m[i].quantity * m[i].unitPrice;

        if (compareDate(m[i].expiryDate, current) < 0)
        {
            m[i].status = 1;
            expiredCount++;

            expiredValue += m[i].stockValue;

            if (highest == -1 ||
                m[i].stockValue > m[highest].stockValue)
                highest = i;
        }
        else if (compareDate(m[i].expiryDate, limit) <= 0)
        {
            m[i].status = 2;
            soonCount++;
        }
        else
        {
            m[i].status = 3;
        }
    }

    printf("\nMedicine Results:\n");

    for (i = 0; i < n; i++)
    {
        printf("\nMedicine: %s\n", m[i].name);

        if (m[i].status == 1)
            printf("Status: EXPIRED\n");
        else if (m[i].status == 2)
            printf("Status: EXPIRING SOON\n");
        else
            printf("Status: SAFE\n");
    }

    if (expiredCount == 0)
    {
        printf("\nNO EXPIRED STOCK\n");
    }
    else
    {
        printf("\nTotal Expired Stock Value: %.2f\n",
               expiredValue);

        printf("Highest Expired Stock Medicine: %s\n",
               m[highest].name);

        printf("Highest Expired Stock Value: %.2f\n",
               m[highest].stockValue);
    }

    printf("Medicines Expiring Soon: %d\n", soonCount);

    return 0;
}