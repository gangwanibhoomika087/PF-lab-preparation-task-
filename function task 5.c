#include <stdio.h>
#include <string.h>
#include <ctype.h>

int countChar(char str[], char ch, int index)
{
    if (str[index] == '\0')
        return 0;

    if (str[index] == ch)
        return 1 + countChar(str, ch, index + 1);

    return countChar(str, ch, index + 1);
}

int isAnagram(char word[], char target[])
{
    int i;

    if (strlen(word) != strlen(target))
        return 0;

    for (i = 0; target[i] != '\0'; i++)
    {
        if (countChar(word, target[i], 0) !=
            countChar(target, target[i], 0))
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    char dictionary[20][50];
    char target[50];

    int n, i;
    int totalAnagrams = 0;

    printf("Enter number of dictionary words: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter word %d: ", i + 1);
        scanf("%49s", dictionary[i]);

        int j;

        for (j = 0; dictionary[i][j] != '\0'; j++)
        {
            dictionary[i][j] =
                tolower((unsigned char)dictionary[i][j]);
        }
    }

    printf("Enter target word: ");
    scanf("%49s", target);

    for (i = 0; target[i] != '\0'; i++)
    {
        target[i] = tolower((unsigned char)target[i]);
    }

    printf("\nValid Anagrams:\n");

    for (i = 0; i < n; i++)
    {
        if (strcmp(dictionary[i], target) != 0 &&
            isAnagram(dictionary[i], target))
        {
            printf("%s\n", dictionary[i]);
            totalAnagrams++;
        }
    }

    printf("Total Anagrams: %d\n", totalAnagrams);

    return 0;
}