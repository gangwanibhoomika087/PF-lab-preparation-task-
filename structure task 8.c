#include <stdio.h>

struct Family
{
    int familyID;
    char familyHeadName[50];
    int numberOfMembers;
    int foodPackages;
};

struct Camp
{
    int campID;
    char locationName[50];
    int availableFoodPackages;
    int numberOfFamilies;
    struct Family families[5];
    int totalPopulation;
    int totalRequiredPackages;
    int shortage;
};

int main()
{
    struct Camp c[10];

    int n, i, j;
    int highestShortage = -1;
    int highestCamp = 0;
    int totalAdditionalPackages = 0;

    printf("Enter number of camps: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter Camp ID: ");
        scanf("%d", &c[i].campID);

        printf("Enter Location Name: ");
        scanf("%49s", c[i].locationName);

        printf("Enter Available Food Packages: ");
        scanf("%d", &c[i].availableFoodPackages);

        printf("Enter Number of Families: ");
        scanf("%d", &c[i].numberOfFamilies);

        c[i].totalPopulation = 0;
        c[i].totalRequiredPackages = 0;

        for (j = 0; j < c[i].numberOfFamilies; j++)
        {
            printf("\nEnter Family ID: ");
            scanf("%d", &c[i].families[j].familyID);

            printf("Enter Family Head Name: ");
            scanf("%49s", c[i].families[j].familyHeadName);

            printf("Enter Number of Members: ");
            scanf("%d", &c[i].families[j].numberOfMembers);

            if (c[i].families[j].numberOfMembers <= 3)
                c[i].families[j].foodPackages = 2;
            else if (c[i].families[j].numberOfMembers <= 6)
                c[i].families[j].foodPackages = 4;
            else
                c[i].families[j].foodPackages = 6;

            c[i].totalPopulation +=
                c[i].families[j].numberOfMembers;

            c[i].totalRequiredPackages +=
                c[i].families[j].foodPackages;
        }

        c[i].shortage =
            c[i].totalRequiredPackages -
            c[i].availableFoodPackages;

        if (c[i].shortage < 0)
            c[i].shortage = 0;

        totalAdditionalPackages += c[i].shortage;

        if (highestShortage == -1 ||
            c[i].shortage > highestShortage)
        {
            highestShortage = c[i].shortage;
            highestCamp = i;
        }
    }

    printf("\nCamp Results:\n");

    for (i = 0; i < n; i++)
    {
        printf("\nCamp ID: %d\n", c[i].campID);

        printf("Location: %s\n", c[i].locationName);

        printf("Total Population: %d\n",
               c[i].totalPopulation);

        printf("Required Food Packages: %d\n",
               c[i].totalRequiredPackages);

        printf("Available Food Packages: %d\n",
               c[i].availableFoodPackages);

        if (c[i].shortage == 0)
            printf("Status: SUFFICIENT\n");
        else
            printf("Status: SHORTAGE\n");

        printf("Shortage: %d\n", c[i].shortage);
    }

    printf("\nCamp With Highest Shortage: %d\n",
           c[highestCamp].campID);

    printf("Highest Shortage: %d\n",
           highestShortage);

    printf("Total Additional Packages Required: %d\n",
           totalAdditionalPackages);

    return 0;
}