#include <stdio.h>
#include <string.h>

int countPresent(char attendance[], int index)
{
    if (attendance[index] == '\0')
        return 0;

    if (attendance[index] == 'P')
        return 1 + countPresent(attendance, index + 1);

    return countPresent(attendance, index + 1);
}

int longestStreak(char attendance[], char ch,
                  int index, int current, int maximum)
{
    if (attendance[index] == '\0')
    {
        if (current > maximum)
            return current;

        return maximum;
    }

    if (attendance[index] == ch)
    {
        current++;

        if (current > maximum)
            maximum = current;
    }
    else
    {
        current = 0;
    }

    return longestStreak(attendance, ch,
                         index + 1, current, maximum);
}

int main()
{
    char attendance[20][31];

    int n, days, i;
    int present;
    int longestPresent;
    int longestAbsent;

    float percentage;

    printf("Enter number of students: ");
    scanf("%d", &n);

    printf("Enter number of working days: ");
    scanf("%d", &days);

    for (i = 0; i < n; i++)
    {
        printf("Enter attendance of student %d: ", i + 1);
        scanf("%30s", attendance[i]);
    }

    for (i = 0; i < n; i++)
    {
        present = countPresent(attendance[i], 0);

        percentage = (present * 100.0) / days;

        longestPresent =
            longestStreak(attendance[i], 'P', 0, 0, 0);

        longestAbsent =
            longestStreak(attendance[i], 'A', 0, 0, 0);

        printf("\nStudent %d:\n", i + 1);

        printf("Attendance: %.2f%%\n", percentage);

        printf("Longest Present Streak: %d\n",
               longestPresent);

        printf("Longest Absent Streak: %d\n",
               longestAbsent);

        if (percentage >= 75 && longestAbsent < 3)
        {
            printf("Status: ELIGIBLE\n");
        }
        else
        {
            printf("Status: NOT ELIGIBLE\n");
        }
    }

    return 0;
}