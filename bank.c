#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account
{
    int accNo;
    char name[50];
    float balance;
};

void createAccount();
void deposit();
void withdraw();
void searchAccount();
void showLastTransactions();

int main()
{
    int choice;

    while(1)
    {
        printf("\n--- Mini Banking System ---\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Search Account\n");
        printf("5. Show Last 5 Transactions\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: searchAccount(); break;
            case 5: showLastTransactions(); break;
            case 6: exit(0);
            default: printf("Invalid choice\n");
        }
    }
}

void createAccount()
{
    struct Account a;
    FILE *fp;

    fp = fopen("accounts.txt","a");

    printf("Enter Account Number: ");
    scanf("%d",&a.accNo);

    printf("Enter Name: ");
    scanf("%s",a.name);

    printf("Enter Initial Balance: ");
    scanf("%f",&a.balance);

    fprintf(fp,"%d %s %.2f\n",a.accNo,a.name,a.balance);

    fclose(fp);

    printf("Account created successfully\n");
}

void deposit()
{
    int accNo;
    float amount;
    struct Account a;

    FILE *fp, *temp;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d",&accNo);

    printf("Enter Amount to Deposit: ");
    scanf("%f",&amount);

    fp = fopen("accounts.txt","r");
    temp = fopen("temp.txt","w");

    while(fscanf(fp,"%d %s %f",&a.accNo,a.name,&a.balance)!=EOF)
    {
        if(a.accNo == accNo)
        {
            a.balance += amount;
            found = 1;

            FILE *log = fopen("transactions.txt","a");
            fprintf(log,"%d Deposit %.2f\n",accNo,amount);
            fclose(log);
        }

        fprintf(temp,"%d %s %.2f\n",a.accNo,a.name,a.balance);
    }

    fclose(fp);
    fclose(temp);

    remove("accounts.txt");
    rename("temp.txt","accounts.txt");

    if(found)
        printf("Deposit successful\n");
    else
        printf("Account not found\n");
}

void withdraw()
{
    int accNo;
    float amount;
    struct Account a;

    FILE *fp, *temp;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d",&accNo);

    printf("Enter Amount to Withdraw: ");
    scanf("%f",&amount);

    fp = fopen("accounts.txt","r");
    temp = fopen("temp.txt","w");

    while(fscanf(fp,"%d %s %f",&a.accNo,a.name,&a.balance)!=EOF)
    {
        if(a.accNo == accNo)
        {
            if(amount > a.balance)
            {
                printf("Insufficient balance\n");
            }
            else
            {
                a.balance -= amount;
                printf("Withdrawal successful\n");

                FILE *log = fopen("transactions.txt","a");
                fprintf(log,"%d Withdraw %.2f\n",accNo,amount);
                fclose(log);
            }

            found = 1;
        }

        fprintf(temp,"%d %s %.2f\n",a.accNo,a.name,a.balance);
    }

    fclose(fp);
    fclose(temp);

    remove("accounts.txt");
    rename("temp.txt","accounts.txt");

    if(!found)
        printf("Account not found\n");
}

void searchAccount()
{
    int accNo;
    struct Account a;
    FILE *fp;

    printf("Enter Account Number: ");
    scanf("%d",&accNo);

    fp = fopen("accounts.txt","r");

    while(fscanf(fp,"%d %s %f",&a.accNo,a.name,&a.balance)!=EOF)
    {
        if(a.accNo == accNo)
        {
            printf("\nAccount Found\n");
            printf("Name: %s\n",a.name);
            printf("Balance: %.2f\n",a.balance);
            fclose(fp);
            return;
        }
    }

    printf("Account not found\n");

    fclose(fp);
}

void showLastTransactions()
{
    FILE *fp;
    char lines[100][100];
    int count = 0;

    fp = fopen("transactions.txt","r");

    if(fp == NULL)
    {
        printf("No transactions yet\n");
        return;
    }

    while(fgets(lines[count],100,fp)!=NULL)
    {
        count++;
    }

    printf("\nLast 5 Transactions:\n");

    int start = count - 5;
    if(start < 0) start = 0;

    for(int i=start;i<count;i++)
    {
        printf("%s",lines[i]);
    }

    fclose(fp);
}