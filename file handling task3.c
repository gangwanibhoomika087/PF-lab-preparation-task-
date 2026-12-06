#include <stdio.h>

int main()
{
    FILE *theory, *lab, *out;
    int rollT[50], marksT[50];
    int rollL[50], marksL[50];
    int n = 0, m = 0;
    int roll, t, l, total;
    int i, j, pass = 0, fail = 0;
    int highest = -1, highRoll = 0;
    char result[10];

    theory = fopen("theory.txt", "r");
    lab = fopen("lab.txt", "r");
    out = fopen("final_results.txt", "w");

    if (theory == NULL || lab == NULL || out == NULL)
    {
        printf("File opening error");
        return 1;
    }

    while (fscanf(theory, "%d %d",
                  &rollT[n], &marksT[n]) == 2)
    {
        n++;
    }

    while (fscanf(lab, "%d %d",
                  &rollL[m], &marksL[m]) == 2)
    {
        m++;
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            if (rollT[i] == rollL[j])
            {
                roll = rollT[i];
                t = marksT[i];
                l = marksL[j];
                total = t + l;

                if (t >= 20 && l >= 10 && total >= 40)
                {
                    sprintf(result, "PASS");
                    pass++;
                }
                else
                {
                    sprintf(result, "FAIL");
                    fail++;
                }

                fprintf(out, "%d %d %d %d %s\n",
                        roll, t, l, total, result);

                if (total > highest)
                {
                    highest = total;
                    highRoll = roll;
                }
            }
        }
    }

    printf("Passed Students: %d\n", pass);
    printf("Failed Students: %d\n", fail);
    printf("Highest Marks Roll Number: %d\n", highRoll);
    printf("Highest Combined Marks: %d\n", highest);

    fclose(theory);
    fclose(lab);
    fclose(out);

    return 0;
}