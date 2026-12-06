#include <stdio.h>
#include <string.h>
#include <ctype.h>

int countKeyword(char message[], char keyword[], int index)
{
    int len = strlen(message);
    int klen = strlen(keyword);

    if (index > len - klen)
        return 0;

    int leftBoundary = (index == 0 ||
                        !isalnum((unsigned char)message[index - 1]));

    int rightBoundary = (index + klen == len ||
                         !isalnum((unsigned char)message[index + klen]));

    if (strncmp(message + index, keyword, klen) == 0 &&
        leftBoundary && rightBoundary)
    {
        return 1 + countKeyword(message, keyword, index + klen);
    }

    return countKeyword(message, keyword, index + 1);
}

int main()
{
    char feedback[10][100];
    char keywords[3][10] = {"late", "broken", "refund"};

    int n, i, j;
    int points[10];
    int highPriority = 0;
    int highestScore = -1;
    int highestMessage = 0;

    printf("Enter number of feedback messages: ");
    scanf("%d", &n);
    getchar();

    for (i = 0; i < n; i++)
    {
        printf("Enter feedback %d: ", i + 1);
        fgets(feedback[i], sizeof(feedback[i]), stdin);

        feedback[i][strcspn(feedback[i], "\n")] = '\0';

        for (j = 0; feedback[i][j] != '\0'; j++)
        {
            feedback[i][j] =
                tolower((unsigned char)feedback[i][j]);
        }
    }

    for (i = 0; i < n; i++)
    {
        points[i] = 0;

        for (j = 0; j < 3; j++)
        {
            points[i] += countKeyword(feedback[i], keywords[j], 0);
        }

        printf("\nFeedback %d: %d points - ",
               i + 1, points[i]);

        if (points[i] >= 2)
        {
            printf("HIGH PRIORITY\n");
            highPriority++;
        }
        else
        {
            printf("NORMAL\n");
        }

        if (points[i] > highestScore)
        {
            highestScore = points[i];
            highestMessage = i;
        }
    }

    printf("\nTotal High Priority Messages: %d\n",
           highPriority);

    printf("Highest Complaint Score: Feedback %d\n",
           highestMessage + 1);

    printf("Highest Score: %d\n", highestScore);

    return 0;
}