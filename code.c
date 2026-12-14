#include <stdio.h>
#include <string.h>

struct Account
{
    int acc_no;
    char name[50];
    char address[100];
    char phone[15];
    char email[50];
    float balance;
};

struct Account accounts[100];
int count = 0;

// Function declarations
void createAccount();
void viewAccount();
void viewAllAccounts();
void depositMoney();
void withdrawMoney();
void deleteAccount();
void saveData();
void loadData();

int main()
{
    int choice;

    loadData();

    do
    {
        printf("\n========== BANKING MANAGEMENT SYSTEM ==========\n");
        printf("1. Create New Account\n");
        printf("2. View Account Details\n");
        printf("3. View All Accounts\n");
        printf("4. Deposit Money\n");
        printf("5. Withdraw Money\n");
        printf("6. Delete Account\n");
        printf("7. Save Data\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                viewAccount();
                break;

            case 3:
                viewAllAccounts();
                break;

            case 4:
                depositMoney();
                break;

            case 5:
                withdrawMoney();
                break;

            case 6:
                deleteAccount();
                break;

            case 7:
                saveData();
                break;

            case 0:
                saveData();
                printf("\nThank you for using our banking system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 0);

    return 0;
}

// Create Account
void createAccount()
{
    if(count >= 100)
    {
        printf("\nAccount limit reached!\n");
        return;
    }

    accounts[count].acc_no = 1001 + count;

    printf("\nEnter Customer Name: ");
    scanf(" %49[^\n]", accounts[count].name);

    printf("Enter Address: ");
    scanf(" %99[^\n]", accounts[count].address);

    printf("Enter Phone Number: ");
    scanf("%14s", accounts[count].phone);

    printf("Enter Email: ");
    scanf("%49s", accounts[count].email);

    accounts[count].balance = 1000.0;

    printf("\nAccount Created Successfully!\n");
    printf("Account Number: %d\n", accounts[count].acc_no);
    printf("Opening Balance: %.2f\n", accounts[count].balance);

    count++;
}

// View Single Account
void viewAccount()
{
    int acc, i, found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc);

    for(i = 0; i < count; i++)
    {
        if(accounts[i].acc_no == acc)
        {
            printf("\n========== ACCOUNT DETAILS ==========\n");
            printf("Account Number : %d\n", accounts[i].acc_no);
            printf("Name           : %s\n", accounts[i].name);
            printf("Address        : %s\n", accounts[i].address);
            printf("Phone          : %s\n", accounts[i].phone);
            printf("Email          : %s\n", accounts[i].email);
            printf("Balance        : %.2f\n", accounts[i].balance);

            found = 1;
            break;
        }
    }

    if(!found)
        printf("\nAccount Not Found!\n");
}

// View All Accounts
void viewAllAccounts()
{
    int i;

    if(count == 0)
    {
        printf("\nNo Accounts Available!\n");
        return;
    }

    printf("\n========== ALL ACCOUNTS ==========\n");

    for(i = 0; i < count; i++)
    {
        printf("\nAccount Number: %d", accounts[i].acc_no);
        printf("\nName: %s", accounts[i].name);
        printf("\nBalance: %.2f\n", accounts[i].balance);
    }

    printf("\nTotal Accounts: %d\n", count);
}

// Deposit Money
void depositMoney()
{
    int acc, i, found = 0;
    float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc);

    for(i = 0; i < count; i++)
    {
        if(accounts[i].acc_no == acc)
        {
            printf("Enter Deposit Amount: ");
            scanf("%f", &amount);

            if(amount <= 0)
            {
                printf("\nInvalid Amount!\n");
                return;
            }

            accounts[i].balance += amount;

            printf("\nDeposit Successful!\n");
            printf("New Balance: %.2f\n", accounts[i].balance);

            found = 1;
            break;
        }
    }

    if(!found)
        printf("\nAccount Not Found!\n");
}

// Withdraw Money
void withdrawMoney()
{
    int acc, i, found = 0;
    float amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc);

    for(i = 0; i < count; i++)
    {
        if(accounts[i].acc_no == acc)
        {
            printf("Enter Withdrawal Amount: ");
            scanf("%f", &amount);

            if(amount <= 0)
            {
                printf("\nInvalid Amount!\n");
                return;
            }

            if(amount > accounts[i].balance)
            {
                printf("\nInsufficient Balance!\n");
                return;
            }

            accounts[i].balance -= amount;

            printf("\nWithdrawal Successful!\n");
            printf("Remaining Balance: %.2f\n", accounts[i].balance);

            found = 1;
            break;
        }
    }

    if(!found)
        printf("\nAccount Not Found!\n");
}

// Delete Account
void deleteAccount()
{
    int acc, i, j, found = 0;

    printf("\nEnter Account Number to Delete: ");
    scanf("%d", &acc);

    for(i = 0; i < count; i++)
    {
        if(accounts[i].acc_no == acc)
        {
            for(j = i; j < count - 1; j++)
            {
                accounts[j] = accounts[j + 1];
            }

            count--;

            printf("\nAccount Deleted Successfully!\n");

            found = 1;
            break;
        }
    }

    if(!found)
        printf("\nAccount Not Found!\n");
}

// Save Data to File
void saveData()
{
    FILE *fp;

    fp = fopen("bankdata.dat", "wb");

    if(fp == NULL)
    {
        printf("\nError Saving Data!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(accounts, sizeof(struct Account), count, fp);

    fclose(fp);

    printf("\nData Saved Successfully!\n");
}

// Load Data from File
void loadData()
{
    FILE *fp;

    fp = fopen("bankdata.dat", "rb");

    if(fp == NULL)
        return;

    if(fread(&count, sizeof(int), 1, fp) != 1 ||
       count < 0 || count > 100)
    {
        count = 0;
        fclose(fp);
        return;
    }

    if(fread(accounts, sizeof(struct Account), count, fp) != (size_t)count)
    {
        count = 0;
    }

    fclose(fp);
}
