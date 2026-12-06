#include <stdio.h>

int main()
{
    FILE *fp, *out;
    char vote;
    int A = 0, B = 0, C = 0;
    int valid = 0, invalid = 0;
    int max;

    fp = fopen("votes.txt", "r");
    out = fopen("election_results.txt", "w");

    if (fp == NULL || out == NULL)
    {
        printf("File opening error");
        return 1;
    }

    while (fscanf(fp, " %c", &vote) == 1)
    {
        if (vote == 'A')
        {
            A++;
            valid++;
        }
        else if (vote == 'B')
        {
            B++;
            valid++;
        }
        else if (vote == 'C')
        {
            C++;
            valid++;
        }
        else
        {
            invalid++;
        }
    }

    fprintf(out, "Candidate A Votes: %d\n", A);
    fprintf(out, "Candidate B Votes: %d\n", B);
    fprintf(out, "Candidate C Votes: %d\n", C);
    fprintf(out, "Total Valid Votes: %d\n", valid);
    fprintf(out, "Total Invalid Votes: %d\n", invalid);

    max = A;

    if (B > max)
        max = B;

    if (C > max)
        max = C;

    if ((A == max && B == max) ||
        (A == max && C == max) ||
        (B == max && C == max))
    {
        fprintf(out, "ELECTION TIED\n");
        printf("ELECTION TIED\n");
    }
    else if (A == max)
    {
        fprintf(out, "Winner: Candidate A\n");
        printf("Winner: Candidate A\n");
    }
    else if (B == max)
    {
        fprintf(out, "Winner: Candidate B\n");
        printf("Winner: Candidate B\n");
    }
    else
    {
        fprintf(out, "Winner: Candidate C\n");
        printf("Winner: Candidate C\n");
    }

    fclose(fp);
    fclose(out);

    return 0;
}