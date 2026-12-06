#include <stdio.h>
#include <string.h>

int commonPrefix(char codes[][30], int n, int position)
{
    int i;

    for (i = 0; i < n; i++)
    {
        if (codes[i][position] == '\0')
            return position;

        if (codes[i][position] != codes[0][position])
            return position;
    }

    return commonPrefix(codes, n, position + 1);
}

int main()
{
    char codes[20][30];
    char prefix[30];

    int n, i;
    int prefixLength;
    int shortestLength;
    int shortestIndex = 0;

    printf("Enter number of parcels: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter tracking code %d: ", i + 1);
        scanf("%29s", codes[i]);
    }

    prefixLength = commonPrefix(codes, n, 0);

    for (i = 0; i < prefixLength; i++)
    {
        prefix[i] = codes[0][i];
    }

    prefix[prefixLength] = '\0';

    if (prefixLength == 0)
    {
        printf("\nNO COMMON PREFIX\n");
    }
    else
    {
        printf("\nLongest Common Prefix: %s\n", prefix);
        printf("Prefix Length: %d\n", prefixLength);
    }

    if (prefixLength < 3)
        printf("MIXED DISPATCH BATCH\n");
    else
        printf("COMMON DISPATCH ROUTE\n");

    shortestLength = strlen(codes[0]);

    for (i = 1; i < n; i++)
    {
        if (strlen(codes[i]) < shortestLength)
        {
            shortestLength = strlen(codes[i]);
            shortestIndex = i;
        }
    }

    printf("Shortest Tracking Code: %s\n",
           codes[shortestIndex]);

    printf("Shortest Length: %d\n", shortestLength);

    return 0;
}