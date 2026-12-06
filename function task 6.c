#include <stdio.h>
#include <string.h>
#include <ctype.h>

void normalize(char original[], char normalized[],
               int index, int outputIndex)
{
    if (original[index] == '\0')
    {
        normalized[outputIndex] = '\0';
        return;
    }

    if (isalnum((unsigned char)original[index]))
    {
        normalized[outputIndex] =
            toupper((unsigned char)original[index]);

        normalize(original, normalized, index + 1,
                  outputIndex + 1);
    }
    else
    {
        normalize(original, normalized, index + 1,
                  outputIndex);
    }
}

int main()
{
    char original[20][60];
    char normalized[20][60];

    int n, i, j;
    int uniqueTickets = 0;
    int duplicateEntries = 0;
    int duplicate;

    printf("Enter number of ticket codes: ");
    scanf("%d", &n);
    getchar();

    for (i = 0; i < n; i++)
    {
        printf("Enter ticket code %d: ", i + 1);

        fgets(original[i], sizeof(original[i]), stdin);

        original[i][strcspn(original[i], "\n")] = '\0';

        normalize(original[i], normalized[i], 0, 0);
    }

    printf("\nOriginal and Normalized Codes:\n");

    for (i = 0; i < n; i++)
    {
        printf("%s -> ", original[i]);

        if (strlen(normalized[i]) == 0)
        {
            printf("INVALID TICKET\n");
        }
        else
        {
            printf("%s\n", normalized[i]);
        }
    }

    for (i = 0; i < n; i++)
    {
        if (strlen(normalized[i]) == 0)
            continue;

        duplicate = 0;

        for (j = 0; j < i; j++)
        {
            if (strlen(normalized[j]) > 0 &&
                strcmp(normalized[i], normalized[j]) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate == 1)
        {
            duplicateEntries++;
        }
        else
        {
            uniqueTickets++;
        }
    }

    printf("\nUnique Valid Tickets: %d\n",
           uniqueTickets);

    printf("Duplicate Entries: %d\n",
           duplicateEntries);

    return 0;
}