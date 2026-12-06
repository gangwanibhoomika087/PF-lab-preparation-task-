#include <stdio.h>

struct Room
{
    char roomType[20];
    float dailyCharges;
};

struct Patient
{
    int patientID;
    char name[50];
    int age;
    int days;
    float treatmentCharges;
    struct Room room;
    float totalBill;
};

int main()
{
    struct Patient p[20];
    int n, i, highest = 0;
    float revenue = 0;

    printf("Enter number of patients: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter Patient ID: ");
        scanf("%d", &p[i].patientID);

        printf("Enter Name: ");
        scanf("%49s", p[i].name);

        printf("Enter Age: ");
        scanf("%d", &p[i].age);

        printf("Enter Room Type (General/Semi-Private/Private): ");
        scanf("%19s", p[i].room.roomType);

        printf("Enter Number of Days: ");
        scanf("%d", &p[i].days);

        printf("Enter Treatment Charges: ");
        scanf("%f", &p[i].treatmentCharges);

        if (p[i].room.roomType[0] == 'G' ||
            p[i].room.roomType[0] == 'g')
            p[i].room.dailyCharges = 2000;
        else if (p[i].room.roomType[0] == 'S' ||
                 p[i].room.roomType[0] == 's')
            p[i].room.dailyCharges = 4000;
        else
            p[i].room.dailyCharges = 7000;

        p[i].totalBill =
            (p[i].room.dailyCharges * p[i].days) +
            p[i].treatmentCharges;

        if (p[i].age >= 60)
            p[i].totalBill *= 0.90;

        revenue += p[i].totalBill;

        if (p[i].totalBill > p[highest].totalBill)
            highest = i;
    }

    printf("\nPatient Bills:\n");

    for (i = 0; i < n; i++)
    {
        printf("\nPatient ID: %d\n", p[i].patientID);
        printf("Name: %s\n", p[i].name);
        printf("Final Bill: %.2f\n", p[i].totalBill);
    }

    printf("\nHighest Bill Patient: %s\n", p[highest].name);
    printf("Highest Bill: %.2f\n", p[highest].totalBill);
    printf("Total Hospital Revenue: %.2f\n", revenue);

    return 0;
}