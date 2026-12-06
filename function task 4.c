#include <stdio.h>
#include <string.h>

int countMotif(char sequence[], char motif[], int index)
{
    int seqLength = strlen(sequence);
    int motifLength = strlen(motif);

    if (index > seqLength - motifLength)
        return 0;

    if (strncmp(sequence + index, motif, motifLength) == 0)
    {
        return 1 + countMotif(sequence, motif, index + 1);
    }

    return countMotif(sequence, motif, index + 1);
}

int main()
{
    char sequences[10][100];
    char motif[21];

    int n, i;
    int count[10];
    int highest = -1;
    int highestSample = 0;
    int noMotif = 0;

    printf("Enter number of DNA sequences: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter DNA sequence %d: ", i + 1);
        scanf("%99s", sequences[i]);
    }

    printf("Enter DNA motif: ");
    scanf("%20s", motif);

    for (i = 0; i < n; i++)
    {
        count[i] = countMotif(sequences[i], motif, 0);

        printf("\nSample %d: %d occurrences\n",
               i + 1, count[i]);

        if (count[i] == 0)
        {
            noMotif++;
        }

        if (count[i] > highest)
        {
            highest = count[i];
            highestSample = i;
        }
    }

    printf("\nHighest Occurrences: Sample %d\n",
           highestSample + 1);

    printf("Samples Without Motif: %d\n", noMotif);

    return 0;
}