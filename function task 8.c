#include <stdio.h>
#include <string.h>

void compress(char original[], char compressed[],
              int index)
{
    int count = 1;
    char temp[20];

    if (original[index] == '\0')
        return;

    while (original[index + count] == original[index])
    {
        count++;
    }

    temp[0] = original[index];
    temp[1] = '\0';

    sprintf(temp + 1, "%d", count);

    strcat(compressed, temp);

    compress(original, compressed, index + count);
}

int main()
{
    char logs[10][81];
    char compressed[10][321];

    int n, i;
    int originalLength;
    int compressedLength;
    int reducedLogs = 0;

    printf("Enter number of delivery logs: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter delivery log %d: ", i + 1);
        scanf("%80s", logs[i]);

        compressed[i][0] = '\0';

        compress(logs[i], compressed[i], 0);
    }

    printf("\nCompression Results:\n");

    for (i = 0; i < n; i++)
    {
        originalLength = strlen(logs[i]);
        compressedLength = strlen(compressed[i]);

        printf("\nLog %d:\n", i + 1);

        printf("Original Log: %s\n", logs[i]);

        printf("Compressed Log: %s\n",
               compressed[i]);

        printf("Original Length: %d\n",
               originalLength);

        printf("Compressed Length: %d\n",
               compressedLength);

        if (compressedLength < originalLength)
        {
            reducedLogs++;
        }
    }

    printf("\nLogs With Reduced Length: %d\n",
           reducedLogs);

    return 0;
}