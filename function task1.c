#include <stdio.h>
#include <string.h>

int binarySearch(char books[][50], int low, int high, char key[])
{
    if (low > high)
        return -1;

    int mid = (low + high) / 2;

    int result = strcmp(books[mid], key);

    if (result == 0)
        return mid;

    if (result > 0)
        return binarySearch(books, low, mid - 1, key);

    return binarySearch(books, mid + 1, high, key);
}

int main()
{
    char books[20][50];
    char temp[50];
    char key[50];
    int n, i, j, position;

    printf("Enter number of books: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter book title %d: ", i + 1);
        scanf("%49s", books[i]);
    }

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (strcmp(books[j], books[j + 1]) > 0)
            {
                strcpy(temp, books[j]);
                strcpy(books[j], books[j + 1]);
                strcpy(books[j + 1], temp);
            }
        }
    }

    printf("\nSorted Catalog:\n");

    for (i = 0; i < n; i++)
    {
        printf("%d. %s\n", i + 1, books[i]);
    }

    printf("\nEnter title to search: ");
    scanf("%49s", key);

    position = binarySearch(books, 0, n - 1, key);

    if (position != -1)
        printf("Book found at position %d\n", position + 1);
    else
        printf("BOOK NOT FOUND\n");

    return 0;
}