#include <stdio.h>

int main()
{
    FILE *fp, *archive, *temp;
    int id, total = 0, cancelled = 0, active = 0;
    char departure[50], arrival[50], status[20];

    fp = fopen("bookings.txt", "r");
    archive = fopen("cancelled_archive.txt", "a");
    temp = fopen("temp.txt", "w");

    if (fp == NULL || archive == NULL || temp == NULL)
    {
        printf("File opening error");
        return 1;
    }

    while (fscanf(fp, "%d %s %s %s",
                  &id, departure, arrival, status) == 4)
    {
        total++;

        if (strcmp(status, "CANCELLED") == 0)
        {
            fprintf(archive, "%d %s %s %s\n",
                    id, departure, arrival, status);
            cancelled++;
        }
        else if (strcmp(status, "ACTIVE") == 0)
        {
            fprintf(temp, "%d %s %s %s\n",
                    id, departure, arrival, status);
            active++;
        }
    }

    fclose(fp);
    fclose(archive);
    fclose(temp);

    remove("bookings.txt");
    rename("temp.txt", "bookings.txt");

    printf("Total Bookings Processed: %d\n", total);
    printf("Cancelled Bookings Transferred: %d\n", cancelled);
    printf("Remaining Active Bookings: %d\n", active);

    return 0;
}