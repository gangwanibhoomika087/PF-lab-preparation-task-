#include <stdio.h>

struct FinancialDetails
{
    float monthlyIncome;
    float monthlyExpenses;
    float existingLoanPayment;
};

struct CreditProfile
{
    int creditScore;
    float requestedLoanAmount;
};

struct Applicant
{
    int applicantID;
    char name[50];
    struct FinancialDetails financial;
    struct CreditProfile credit;
    float dti;
    int eligible;
};

int main()
{
    struct Applicant a[20];
    int n, i, highest = -1;
    float totalLoan = 0;

    printf("Enter number of applicants: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter Applicant ID: ");
        scanf("%d", &a[i].applicantID);

        printf("Enter Name: ");
        scanf("%49s", a[i].name);

        printf("Enter Monthly Income: ");
        scanf("%f", &a[i].financial.monthlyIncome);

        printf("Enter Monthly Expenses: ");
        scanf("%f", &a[i].financial.monthlyExpenses);

        printf("Enter Existing Loan Payment: ");
        scanf("%f", &a[i].financial.existingLoanPayment);

        printf("Enter Credit Score: ");
        scanf("%d", &a[i].credit.creditScore);

        printf("Enter Requested Loan Amount: ");
        scanf("%f", &a[i].credit.requestedLoanAmount);

        a[i].dti =
            ((a[i].financial.monthlyExpenses +
              a[i].financial.existingLoanPayment) /
             a[i].financial.monthlyIncome) *
            100;

        if (a[i].financial.monthlyIncome >= 50000 &&
            a[i].dti <= 40 &&
            a[i].credit.creditScore >= 650)
        {
            a[i].eligible = 1;

            totalLoan += a[i].credit.requestedLoanAmount;

            if (highest == -1 ||
                a[i].credit.creditScore >
                    a[highest].credit.creditScore)
                highest = i;
        }
        else
        {
            a[i].eligible = 0;
        }
    }

    printf("\nApplicant Results:\n");

    for (i = 0; i < n; i++)
    {
        printf("\nApplicant ID: %d\n", a[i].applicantID);
        printf("DTI: %.2f%%\n", a[i].dti);
        printf("Credit Score: %d\n",
               a[i].credit.creditScore);

        if (a[i].eligible)
            printf("Status: ELIGIBLE\n");
        else
            printf("Status: REJECTED\n");
    }

    printf("\nTotal Eligible Loan Amount: %.2f\n",
           totalLoan);

    if (highest != -1)
    {
        printf("Highest Credit Score Applicant: %s\n",
               a[highest].name);

        printf("Credit Score: %d\n",
               a[highest].credit.creditScore);
    }
    else
    {
        printf("NO ELIGIBLE APPLICANTS\n");
    }

    return 0;
}