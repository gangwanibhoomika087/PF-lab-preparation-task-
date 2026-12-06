#include <stdio.h>

struct Student
{
    char rollNumber[20];
    char name[50];
    int semester;
};

struct Room
{
    int roomNumber;
    int floorNumber;
    int numberOfOccupants;
    struct Student students[3];
};

int main()
{
    struct Room rooms[15];

    int n, i, j;
    int totalStudents = 0;
    int totalBeds = 0;
    int highest = 0;
    int found = 0;
    char searchRoll[20];

    printf("Enter number of rooms: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter Room Number: ");
        scanf("%d", &rooms[i].roomNumber);

        printf("Enter Floor Number: ");
        scanf("%d", &rooms[i].floorNumber);

        printf("Enter Number of Occupants: ");
        scanf("%d", &rooms[i].numberOfOccupants);

        for (j = 0; j < rooms[i].numberOfOccupants; j++)
        {
            printf("\nEnter Roll Number: ");
            scanf("%19s", rooms[i].students[j].rollNumber);

            printf("Enter Student Name: ");
            scanf("%49s", rooms[i].students[j].name);

            printf("Enter Semester: ");
            scanf("%d", &rooms[i].students[j].semester);
        }

        totalStudents += rooms[i].numberOfOccupants;

        totalBeds += 3 - rooms[i].numberOfOccupants;

        if (rooms[i].numberOfOccupants > highest)
            highest = rooms[i].numberOfOccupants;
    }

    printf("\nEnter Roll Number to Search: ");
    scanf("%19s", searchRoll);

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < rooms[i].numberOfOccupants; j++)
        {
            if (strcmp(rooms[i].students[j].rollNumber,
                       searchRoll) == 0)
            {
                printf("\nStudent Found\n");

                printf("Name: %s\n",
                       rooms[i].students[j].name);

                printf("Roll Number: %s\n",
                       rooms[i].students[j].rollNumber);

                printf("Semester: %d\n",
                       rooms[i].students[j].semester);

                printf("Room Number: %d\n",
                       rooms[i].roomNumber);

                found = 1;
            }
        }
    }

    if (!found)
        printf("STUDENT NOT FOUND\n");

    printf("\nRoom Available Beds:\n");

    for (i = 0; i < n; i++)
    {
        printf("Room %d: %d beds\n",
               rooms[i].roomNumber,
               3 - rooms[i].numberOfOccupants);
    }

    printf("\nHighest Occupancy Rooms:\n");

    for (i = 0; i < n; i++)
    {
        if (rooms[i].numberOfOccupants == highest)
        {
            printf("Room %d\n", rooms[i].roomNumber);
        }
    }

    printf("Total Students: %d\n", totalStudents);

    printf("Total Available Beds: %d\n", totalBeds);

    return 0;
}