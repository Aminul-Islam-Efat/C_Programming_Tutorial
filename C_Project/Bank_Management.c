#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TX 20
#define BRANCH_COUNT 4
#define DATA_FILE "bank_data.dat"

/* 2D String: Available branch names */
const char branchNames[BRANCH_COUNT][30] = {
    "Dhaka Main",
    "Chattogram Agrabad",
    "Sylhet Zindabazar",
    "Rajshahi Shaheb Bazar"};

typedef struct
{
    int accountNumber;
    char name[50];
    char phone[20];
    char accountType[20];
    char branch[30];
    int pin;
    double balance;
    double txHistory[MAX_TX];
    int txCount;      /* Currently stored entries in txHistory (up to MAX_TX) */
    int totalTxCount; /* Lifetime transaction count */
    int active;
} Account;

/* Function Prototypes */
void syncMatrixFromAccounts(Account accounts[], int count, int matrix[][3]);
void printAllAccountsAudit(Account accounts[], int count, int matrix[][3]);
int findAccountIndex(Account accounts[], int count, int accNo);
int isAccountNumberExists(Account accounts[], int count, int accNo);
void recordTransaction(Account *acc, double amount);
void createAccount(Account accounts[], int *count, int matrix[][3]);
void depositMoney(Account accounts[], int count, int matrix[][3]);
void withdrawMoney(Account accounts[], int count, int matrix[][3]);
void transferMoney(Account accounts[], int count, int matrix[][3]);
void checkAccountDetails(Account accounts[], int count);
void closeAccount(Account accounts[], int count, int matrix[][3]);
void saveToFile(Account accounts[], int count);
int loadFromFile(Account accounts[]);
void clearInputBuffer(void);

int main(void)
{
    Account accounts[MAX_ACCOUNTS];
    /* 2D Array: [i][0] = Account No, [i][1] = PIN, [i][2] = Stored Tx Count */
    int accountMatrix[MAX_ACCOUNTS][3];
    int accountCount = 0;
    int choice = 0;

    accountCount = loadFromFile(accounts);
    syncMatrixFromAccounts(accounts, accountCount, accountMatrix);

    /* Main loop: runs until user chooses 8 (Exit) */
    do
    {
        printf("\n======================================================\n");
        printf("                    BANK MANAGEMENT SYSTEM (C)           \n");
        printf("======================================================\n");
        printf("1. Create New Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Transfer Money Between Accounts\n");
        printf("5. View Account Details & Transaction History\n");
        printf("6. Close Account\n");
        printf("7. View All Accounts & Nested Transaction Audit\n");
        printf("8. Save & Exit\n");
        printf("------------------------------------------------------\n");
        printf("Enter your choice (1-8): ");

        if (scanf("%d", &choice) != 1)
        {
            printf("[Error] Invalid input! Please enter a number (1-8).\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
            createAccount(accounts, &accountCount, accountMatrix);
            saveToFile(accounts, accountCount);
            break;
        case 2:
            depositMoney(accounts, accountCount, accountMatrix);
            saveToFile(accounts, accountCount);
            break;
        case 3:
            withdrawMoney(accounts, accountCount, accountMatrix);
            saveToFile(accounts, accountCount);
            break;
        case 4:
            transferMoney(accounts, accountCount, accountMatrix);
            saveToFile(accounts, accountCount);
            break;
        case 5:
            checkAccountDetails(accounts, accountCount);
            break;
        case 6:
            closeAccount(accounts, accountCount, accountMatrix);
            saveToFile(accounts, accountCount);
            break;
        case 7:
            printAllAccountsAudit(accounts, accountCount, accountMatrix);
            break;
        case 8:
            saveToFile(accounts, accountCount);
            printf("\nData saved successfully to '%s'. Goodbye!\n", DATA_FILE);
            break;
        default:
            printf("[Warning] Choice must be between 1 and 8.\n");
            break;
        }
    } while (choice != 8);

    return 0;
}

void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* discard extra characters */
    }
}

void syncMatrixFromAccounts(Account accounts[], int count, int matrix[][3])
{
    for (int i = 0; i < count; i++)
    {
        matrix[i][0] = accounts[i].accountNumber;
        matrix[i][1] = accounts[i].pin;
        matrix[i][2] = accounts[i].txCount;
    }
}

/* Finds index of an ACTIVE account */
int findAccountIndex(Account accounts[], int count, int accNo)
{
    for (int i = 0; i < count; i++)
    {
        if (accounts[i].accountNumber == accNo && accounts[i].active == 1)
        {
            return i;
        }
    }
    return -1;
}

/* Checks if an account number exists across both active and closed accounts */
int isAccountNumberExists(Account accounts[], int count, int accNo)
{
    for (int i = 0; i < count; i++)
    {
        if (accounts[i].accountNumber == accNo)
        {
            return 1;
        }
    }
    return 0;
}

void recordTransaction(Account *acc, double amount)
{
    if (acc->txCount < MAX_TX)
    {
        acc->txHistory[acc->txCount] = amount;
        acc->txCount++;
    }
    else
    {
        /* Shift older entries left using a loop to keep the latest MAX_TX transactions */
        for (int i = 1; i < MAX_TX; i++)
        {
            acc->txHistory[i - 1] = acc->txHistory[i];
        }
        acc->txHistory[MAX_TX - 1] = amount;
    }
    acc->totalTxCount++;
}

void createAccount(Account accounts[], int *count, int matrix[][3])
{
    if (*count >= MAX_ACCOUNTS)
    {
        printf("[Error] Maximum account capacity (%d) reached.\n", MAX_ACCOUNTS);
        return;
    }

    Account newAcc;
    memset(&newAcc, 0, sizeof(Account));
    int branchChoice = 0;
    int typeChoice = 0;
    double initialDeposit = 0.0;

    printf("\n--- Create New Account ---\n");
    printf("Enter Account Number (e.g., 1001): ");
    if (scanf("%d", &newAcc.accountNumber) != 1 || newAcc.accountNumber <= 0)
    {
        printf("[Error] Invalid account number. Must be a positive integer.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (isAccountNumberExists(accounts, *count, newAcc.accountNumber))
    {
        printf("[Error] Account number %d already exists (active or closed)!\n", newAcc.accountNumber);
        return;
    }

    printf("Enter Customer Full Name: ");
    if (fgets(newAcc.name, sizeof(newAcc.name), stdin) == NULL)
    {
        printf("[Error] Failed to read name.\n");
        return;
    }
    newAcc.name[strcspn(newAcc.name, "\n")] = '\0';

    if (strlen(newAcc.name) == 0)
    {
        printf("[Error] Name cannot be empty.\n");
        return;
    }

    printf("Enter Phone Number: ");
    if (fgets(newAcc.phone, sizeof(newAcc.phone), stdin) == NULL)
    {
        printf("[Error] Failed to read phone number.\n");
        return;
    }
    newAcc.phone[strcspn(newAcc.phone, "\n")] = '\0';

    if (strlen(newAcc.phone) == 0)
    {
        printf("[Error] Phone number cannot be empty.\n");
        return;
    }

    printf("Select Account Type (1 = Savings, 2 = Current): ");
    if (scanf("%d", &typeChoice) != 1)
    {
        printf("[Error] Invalid account type input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (typeChoice == 1)
    {
        strcpy(newAcc.accountType, "Savings");
    }
    else if (typeChoice == 2)
    {
        strcpy(newAcc.accountType, "Current");
    }
    else
    {
        printf("[Error] Invalid account type.\n");
        return;
    }

    /* Loop + 2D String display for branch selection */
    printf("Available Branches:\n");
    for (int b = 0; b < BRANCH_COUNT; b++)
    {
        printf("  %d. %s\n", b + 1, branchNames[b]);
    }
    printf("Select Branch (1-%d): ", BRANCH_COUNT);
    if (scanf("%d", &branchChoice) != 1)
    {
        printf("[Error] Invalid branch input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (branchChoice < 1 || branchChoice > BRANCH_COUNT)
    {
        printf("[Error] Invalid branch selection.\n");
        return;
    }
    strcpy(newAcc.branch, branchNames[branchChoice - 1]);

    printf("Set 4-digit PIN (1000-9999): ");
    if (scanf("%d", &newAcc.pin) != 1)
    {
        printf("[Error] Invalid PIN input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (newAcc.pin < 1000 || newAcc.pin > 9999)
    {
        printf("[Error] PIN must be a 4-digit number (1000-9999).\n");
        return;
    }

    printf("Enter Initial Deposit (minimum 500.00): ");
    if (scanf("%lf", &initialDeposit) != 1)
    {
        printf("[Error] Invalid deposit amount.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (initialDeposit < 500.0)
    {
        printf("[Error] Initial deposit must be at least 500.00.\n");
        return;
    }

    newAcc.balance = initialDeposit;
    newAcc.txCount = 0;
    newAcc.totalTxCount = 0;
    newAcc.active = 1;
    recordTransaction(&newAcc, initialDeposit);

    accounts[*count] = newAcc;
    matrix[*count][0] = newAcc.accountNumber;
    matrix[*count][1] = newAcc.pin;
    matrix[*count][2] = newAcc.txCount;
    (*count)++;

    printf("[Success] Account #%d created for %s (%s Branch).\n",
           newAcc.accountNumber, newAcc.name, newAcc.branch);
}

void depositMoney(Account accounts[], int count, int matrix[][3])
{
    int accNo, idx;
    double amount;

    printf("\n--- Deposit Money ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &accNo) != 1)
    {
        printf("[Error] Invalid account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    idx = findAccountIndex(accounts, count, accNo);
    if (idx == -1)
    {
        printf("[Error] Active account not found.\n");
        return;
    }

    printf("Enter Deposit Amount: ");
    if (scanf("%lf", &amount) != 1)
    {
        printf("[Error] Invalid amount input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (amount <= 0.0)
    {
        printf("[Error] Deposit amount must be greater than 0.\n");
        return;
    }

    accounts[idx].balance += amount;
    recordTransaction(&accounts[idx], amount);
    matrix[idx][2] = accounts[idx].txCount;

    printf("[Success] Deposited %.2f. New Balance: %.2f\n", amount, accounts[idx].balance);
}

void withdrawMoney(Account accounts[], int count, int matrix[][3])
{
    int accNo, pin, idx;
    double amount;

    printf("\n--- Withdraw Money ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &accNo) != 1)
    {
        printf("[Error] Invalid account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Enter PIN: ");
    if (scanf("%d", &pin) != 1)
    {
        printf("[Error] Invalid PIN format.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    idx = findAccountIndex(accounts, count, accNo);
    if (idx == -1)
    {
        printf("[Error] Active account not found.\n");
        return;
    }

    if (accounts[idx].pin != pin)
    {
        printf("[Error] Incorrect PIN!\n");
        return;
    }

    printf("Enter Withdrawal Amount: ");
    if (scanf("%lf", &amount) != 1)
    {
        printf("[Error] Invalid amount input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (amount <= 0.0)
    {
        printf("[Error] Withdrawal amount must be greater than 0.\n");
        return;
    }

    if (amount > accounts[idx].balance)
    {
        printf("[Error] Insufficient balance! Current balance: %.2f\n", accounts[idx].balance);
        return;
    }

    accounts[idx].balance -= amount;
    recordTransaction(&accounts[idx], -amount);
    matrix[idx][2] = accounts[idx].txCount;

    printf("[Success] Withdrawn %.2f. Remaining Balance: %.2f\n", amount, accounts[idx].balance);
}

void transferMoney(Account accounts[], int count, int matrix[][3])
{
    int senderAcc, receiverAcc, pin, sIdx, rIdx;
    double amount;

    printf("\n--- Fund Transfer ---\n");
    printf("Enter Sender Account Number: ");
    if (scanf("%d", &senderAcc) != 1)
    {
        printf("[Error] Invalid sender account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Enter Sender PIN: ");
    if (scanf("%d", &pin) != 1)
    {
        printf("[Error] Invalid PIN format.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Enter Receiver Account Number: ");
    if (scanf("%d", &receiverAcc) != 1)
    {
        printf("[Error] Invalid receiver account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (senderAcc == receiverAcc)
    {
        printf("[Error] Sender and receiver accounts cannot be the same.\n");
        return;
    }

    sIdx = findAccountIndex(accounts, count, senderAcc);
    rIdx = findAccountIndex(accounts, count, receiverAcc);

    if (sIdx == -1 || rIdx == -1)
    {
        printf("[Error] One or both accounts are invalid or inactive.\n");
        return;
    }

    if (accounts[sIdx].pin != pin)
    {
        printf("[Error] Incorrect sender PIN!\n");
        return;
    }

    printf("Enter Transfer Amount: ");
    if (scanf("%lf", &amount) != 1)
    {
        printf("[Error] Invalid transfer amount.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (amount <= 0.0)
    {
        printf("[Error] Transfer amount must be positive.\n");
        return;
    }

    if (amount > accounts[sIdx].balance)
    {
        printf("[Error] Insufficient balance for transfer.\n");
        return;
    }

    accounts[sIdx].balance -= amount;
    accounts[rIdx].balance += amount;

    recordTransaction(&accounts[sIdx], -amount);
    recordTransaction(&accounts[rIdx], amount);

    matrix[sIdx][2] = accounts[sIdx].txCount;
    matrix[rIdx][2] = accounts[rIdx].txCount;

    printf("[Success] Transferred %.2f from #%d to #%d.\n", amount, senderAcc, receiverAcc);
    printf("Your New Balance: %.2f\n", accounts[sIdx].balance);
}

void checkAccountDetails(Account accounts[], int count)
{
    int accNo, pin, idx;

    printf("\n--- Account Details ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &accNo) != 1)
    {
        printf("[Error] Invalid account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Enter PIN: ");
    if (scanf("%d", &pin) != 1)
    {
        printf("[Error] Invalid PIN format.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    idx = findAccountIndex(accounts, count, accNo);
    if (idx == -1)
    {
        printf("[Error] Active account not found.\n");
        return;
    }

    if (accounts[idx].pin != pin)
    {
        printf("[Error] Incorrect PIN!\n");
        return;
    }

    Account *a = &accounts[idx];
    printf("\nAccount No         : %d\n", a->accountNumber);
    printf("Holder Name        : %s\n", a->name);
    printf("Phone              : %s\n", a->phone);
    printf("Account Type       : %s\n", a->accountType);
    printf("Branch             : %s\n", a->branch);
    printf("Balance            : %.2f\n", a->balance);
    printf("Total Transactions : %d (Showing latest %d)\n", a->totalTxCount, a->txCount);

    for (int t = 0; t < a->txCount; t++)
    {
        if (a->txHistory[t] >= 0)
        {
            printf("  %d. [CREDIT] Deposit / Transfer In  : +%.2f\n", t + 1, a->txHistory[t]);
        }
        else
        {
            printf("  %d. [DEBIT]  Withdraw / Transfer Out: %.2f\n", t + 1, a->txHistory[t]);
        }
    }
}

void closeAccount(Account accounts[], int count, int matrix[][3])
{
    int accNo, pin, idx;

    printf("\n--- Close Account ---\n");
    printf("Enter Account Number: ");
    if (scanf("%d", &accNo) != 1)
    {
        printf("[Error] Invalid account number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Enter PIN: ");
    if (scanf("%d", &pin) != 1)
    {
        printf("[Error] Invalid PIN format.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    idx = findAccountIndex(accounts, count, accNo);
    if (idx == -1)
    {
        printf("[Error] Active account not found.\n");
        return;
    }

    if (accounts[idx].pin != pin)
    {
        printf("[Error] Incorrect PIN!\n");
        return;
    }

    printf("Closing account #%d (%s). Final payout balance: %.2f\n",
           accounts[idx].accountNumber, accounts[idx].name, accounts[idx].balance);
    accounts[idx].active = 0;
    accounts[idx].balance = 0.0;
    matrix[idx][2] = 0;

    printf("[Success] Account closed.\n");
}

/* Nested Loop: prints each active account and each transaction in its history */
void printAllAccountsAudit(Account accounts[], int count, int matrix[][3])
{
    int activeFound = 0;

    printf("\n--- All Active Accounts & Nested Transaction Audit ---\n");
    for (int i = 0; i < count; i++)
    {
        if (accounts[i].active == 1)
        {
            activeFound = 1;
            printf("\n[Row %d | Matrix Acc:%d | StoredTx:%d | TotalTx:%d] %s (%s - %s) | Bal: %.2f\n",
                   i,
                   matrix[i][0],
                   matrix[i][2],
                   accounts[i].totalTxCount,
                   accounts[i].name,
                   accounts[i].accountType,
                   accounts[i].branch,
                   accounts[i].balance);

            /* Inner loop over transaction array for this account */
            if (accounts[i].txCount == 0)
            {
                printf("   No transactions recorded.\n");
            }
            else
            {
                for (int j = 0; j < accounts[i].txCount; j++)
                {
                    const char *label = (accounts[i].txHistory[j] >= 0) ? "CREDIT" : "DEBIT ";
                    printf("   Tx %d [%s]: %+.2f\n", j + 1, label, accounts[i].txHistory[j]);
                }
            }
        }
    }

    if (!activeFound)
    {
        printf("No active accounts found.\n");
    }
}

void saveToFile(Account accounts[], int count)
{
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL)
    {
        printf("[Error] Could not open '%s' for saving.\n", DATA_FILE);
        return;
    }
    if (fwrite(&count, sizeof(int), 1, fp) != 1 ||
        fwrite(accounts, sizeof(Account), count, fp) != (size_t)count)
    {
        printf("[Error] Failed while writing data to '%s'.\n", DATA_FILE);
    }
    fclose(fp);
}

int loadFromFile(Account accounts[])
{
    FILE *fp = fopen(DATA_FILE, "rb");
    int count = 0;

    if (fp == NULL)
    {
        return 0;
    }
    if (fread(&count, sizeof(int), 1, fp) != 1 || count < 0 || count > MAX_ACCOUNTS)
    {
        fclose(fp);
        return 0;
    }
    if (fread(accounts, sizeof(Account), count, fp) != (size_t)count)
    {
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return count;
}
