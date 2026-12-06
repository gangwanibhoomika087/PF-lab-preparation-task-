#include <stdio.h>

int main()
{
    FILE *fp, *out;
    int id, priority, waiting;
    char name[50];
    int total = 0, urgent = 0, sum = 0;

    fp = fopen("patients.txt", "r");
    out = fopen("urgent_patients.txt", "w");

    if (fp == NULL || out == NULL)
    {
        printf("File opening error");
        return 1;
    }

    while (fscanf(fp, "%d %s %d %d",
                  &id, name, &priority, &waiting) == 4)
    {
        printf("%d %s %d %d\n",
               id, name, priority, waiting);

        total++;
        sum += waiting;

        if (priority == 1 || waiting > 60)
        {
            fprintf(out, "%d %s %d %d\n",
                    id, name, priority, waiting);
            urgent++;
        }
    }

    printf("Total Patients: %d\n", total);
    printf("Urgent Patients: %d\n", urgent);

    if (total > 0)
        printf("Average Waiting Time: %.2f\n",
               (float)sum / total);

    fclose(fp);
    fclose(out);

    return 0;
}