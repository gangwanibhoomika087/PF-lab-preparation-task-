#include <stdio.h>

int main()
{
    FILE *fp, *out;
    int id, due, ret, late, fine;
    char title[50];
    int total = 0, lateCount = 0, totalFine = 0;
    int highestFine = 0, highID = 0;

    fp = fopen("book_returns.txt", "r");
    out = fopen("fine_report.txt", "w");

    if (fp == NULL || out == NULL)
    {
        printf("File opening error");
        return 1;
    }

    while (fscanf(fp, "%d %s %d %d",
                  &id, title, &due, &ret) == 4)
    {
        total++;

        late = ret - due;

        if (late > 0)
        {
            fine = late * 20;

            fprintf(out, "%d %s %d %d\n",
                    id, title, late, fine);

            lateCount++;
            totalFine += fine;

            if (fine > highestFine)
            {
                highestFine = fine;
                highID = id;
            }
        }
    }

    printf("Total Books Returned: %d\n", total);
    printf("Late Returns: %d\n", lateCount);
    printf("Total Fine Collected: Rs. %d\n", totalFine);
    printf("Book ID with Highest Fine: %d\n", highID);
    printf("Highest Fine: Rs. %d\n", highestFine);

    fclose(fp);
    fclose(out);

    return 0;
}