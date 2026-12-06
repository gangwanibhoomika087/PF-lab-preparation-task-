#include <stdio.h>
#include <string.h>

int main()
{
    FILE *fp, *out;
    char username[50];
    char names[50][50];
    char status[20];
    int failures[50] = {0};
    int n = 0, i, found;
    int success = 0, failed = 0;
    int highest = 0, highIndex = 0;

    fp = fopen("login_logs.txt", "r");
    out = fopen("suspicious_users.txt", "w");

    if (fp == NULL || out == NULL)
    {
        printf("File opening error");
        return 1;
    }

    while (fscanf(fp, "%s %s", username, status) == 2)
    {
        if (strcmp(status, "SUCCESS") == 0)
        {
            success++;
        }
        else if (strcmp(status, "FAIL") == 0)
        {
            failed++;
        }

        found = -1;

        for (i = 0; i < n; i++)
        {
            if (strcmp(names[i], username) == 0)
            {
                found = i;
                break;
            }
        }

        if (found == -1)
        {
            strcpy(names[n], username);
            failures[n] = 0;
            found = n;
            n++;
        }

        if (strcmp(status, "FAIL") == 0)
        {
            failures[found]++;
        }
    }

    for (i = 0; i < n; i++)
    {
        if (failures[i] >= 3)
        {
            fprintf(out, "%s %d\n",
                    names[i], failures[i]);
        }

        if (failures[i] > highest)
        {
            highest = failures[i];
            highIndex = i;
        }
    }

    printf("Total Unique Users: %d\n", n);
    printf("Total Successful Attempts: %d\n", success);
    printf("Total Failed Attempts: %d\n", failed);
    printf("User with Highest Failed Attempts: %s\n",
           names[highIndex]);
    printf("Highest Failure Count: %d\n", highest);

    fclose(fp);
    fclose(out);

    return 0;
}