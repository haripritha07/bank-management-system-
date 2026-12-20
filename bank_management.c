#include <stdio.h>
#include <string.h>
#include <time.h> /* for system date and time */

/* union - a person gives either Aadhaar number or PAN, not both */
union IdProof {
    long long aadhaar;
    char pan[11];
};

/* structure - all details of one customer */
struct Account {
    int accNo;
    char name[30];
    int pin;
    int idType; /* 1 = Aadhaar, 2 = PAN */
    union IdProof id;
    float balance;
    float loan;           /* loan amount still to be paid */
    float creditUsed;     /* credit card bill to be paid */
    float schemeAmount;   /* money invested in a scheme */
    float schemeMaturity; /* money we get back from the scheme */
};

struct Account acc[100]; /* array of structures */
int n = 0;               /* number of accounts */

/* ---------------- system date and time ---------------- */
void showTime() {
    time_t now = time(NULL);               /* get current system time */
    struct tm *local = localtime(&now);    /* convert to local time */
    printf("Date: %02d-%02d-%d  Time: %02d:%02d:%02d\n",
           local->tm_mday, local->tm_mon + 1, local->tm_year + 1900,
           local->tm_hour, local->tm_min, local->tm_sec);
}

/* ---------------- file handling ---------------- */
void loadData() {
    FILE *fp;
    fp = fopen("accounts.dat", "rb");
    if (fp == NULL)
        return; /* file not created yet */
    n = fread(acc, sizeof(struct Account), 100, fp);
    fclose(fp);
}

void saveData() {
    FILE *fp;
    fp = fopen("accounts.dat", "wb");
    fwrite(acc, sizeof(struct Account), n, fp);
    fclose(fp);
}

void saveTransaction(int accNo, char type[], float amount, float balance)
{
    FILE *fp;
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    fp = fopen("transactions.txt", "a");
    fprintf(fp, "%d %s %.2f %.2f %02d-%02d-%d %02d:%02d:%02d\n",
            accNo, type, amount, balance,
            local->tm_mday, local->tm_mon + 1, local->tm_year + 1900,
            local->tm_hour, local->tm_min, local->tm_sec);
    fclose(fp);
}

void showTransactions(int accNo) {
    FILE *fp;
    int no, found = 0;
    char type[20], date[15], clk[15];
    float amount, balance;
    fp = fopen("transactions.txt", "r");
    if (fp == NULL) {
        printf("No transactions yet.\n");
        return;
    }
    printf("\nType            Amount      Balance     Date        Time\n");
    printf("------------------------------------------------------------\n");
    while (fscanf(fp, "%d %s %f %f %s %s", &no, type, &amount,
                  &balance, date, clk) == 6) {
        if (no == accNo) {
            printf("%-15s %-11.2f %-11.2f %-11s %s\n", type, amount,
                   balance, date, clk);
            found = 1;
        }
    }
    if (found == 0)
        printf("No transactions for this account.\n");
    fclose(fp);
}

/* search transactions by a word, uses strstr */
void searchTransactions(int accNo) {
    FILE *fp;
    int no, found = 0;
    char type[20], date[15], clk[15], word[20];
    float amount, balance;
    printf("Enter word to search (example: LOAN, CARD, DEPOSIT): ");
    scanf("%s", word);
    fp = fopen("transactions.txt", "r");
    if (fp == NULL) {
        printf("No transactions yet.\n");
        return;
    }
    printf("\nType            Amount      Balance     Date        Time\n");
    printf("------------------------------------------------------------\n");
    while (fscanf(fp, "%d %s %f %f %s %s", &no, type, &amount,
                  &balance, date, clk) == 6) {
        if (no == accNo && strstr(type, word) != NULL) { /* strstr - find word */
            printf("%-15s %-11.2f %-11.2f %-11s %s\n", type, amount,
                   balance, date, clk);
            found = 1;
        }
    }
    if (found == 0)
        printf("No transaction contains the word %s.\n", word);
    fclose(fp);
}

/* forgot account number: find it using the name, uses strcmp */

/* remove leftover characters (like the Enter key) from the input */
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* read a full name with spaces */
void getName(char name[], int size) {
    int len;
    fgets(name, size, stdin); /* reads the whole line */
    len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') /* remove the newline at the end */
        name[len - 1] = '\0';
}

void findAccountByName() {
    char name[30];
    int i, found = 0;
    clearBuffer();
    printf("Enter your name: ");
    getName(name, 30);
    for (i = 0; i < n; i++) {
        if (strcmp(acc[i].name, name) == 0) { /* strcmp - compare strings */
            printf("Account number of %s is %d\n", acc[i].name,
                   acc[i].accNo);
            found = 1;
        }
    }
    if (found == 0)
        printf("No account found with this name.\n");
}

/* ---------------- new user ---------------- */
void createAccount() {
    float amount;
    char temp[50];
    acc[n].accNo = 1001 + n;
    clearBuffer();
    printf("Enter your full name: ");
    getName(acc[n].name, 30);
    printf("Set a 4 digit PIN: ");
    scanf("%d", &acc[n].pin);
    printf("ID proof (1 - Aadhaar, 2 - PAN): ");
    scanf("%d", &acc[n].idType);
    if (acc[n].idType == 1) {
        printf("Enter Aadhaar number: ");
        scanf("%lld", &acc[n].id.aadhaar);
    } else {
        acc[n].idType = 2;
        printf("Enter PAN number (10 characters): ");
        scanf("%s", temp);
        while (strlen(temp) != 10) { /* strlen - find length */
            printf("PAN must have exactly 10 characters. Enter again: ");
            scanf("%s", temp);
        }
        strcpy(acc[n].id.pan, temp); /* strcpy - copy string */
    }
    printf("Opening deposit (minimum 500): ");
    scanf("%f", &amount);
    while (amount < 500) {
        printf("Minimum is 500. Enter again: ");
        scanf("%f", &amount);
    }
    acc[n].balance = amount;
    acc[n].loan = 0;
    acc[n].creditUsed = 0;
    acc[n].schemeAmount = 0;
    acc[n].schemeMaturity = 0;
    saveTransaction(acc[n].accNo, "OPEN", amount, amount);
    printf("\nAccount created. Your account number is %d\n",
           acc[n].accNo);
    n++;
    saveData();
}

/* ---------------- existing user: login ---------------- */
int login() {
    int accNo, pin, i, k;
    printf("Enter account number: ");
    scanf("%d", &accNo);
    for (i = 0; i < n; i++) {
        if (acc[i].accNo == accNo) {
            for (k = 1; k <= 3; k++) { /* 3 chances for PIN */
                printf("Enter PIN: ");
                scanf("%d", &pin);
                if (pin == acc[i].pin) {
                    printf("\nLogin successful. Welcome %s!\n", acc[i].name);
                    return i;
                }
                printf("Wrong PIN.\n");
            }
            printf("Too many wrong attempts.\n");
            return -1;
        }
    }
    printf("Account not found.\n");
    return -1;
}

/* ---------------- check balance ---------------- */
void checkBalance(int i) {
    char userId[50];
    strcpy(userId, acc[i].name); /* copy name */
    strcat(userId, "@bank");     /* strcat - join strings */
    int k;
    for (k = 0; userId[k] != '\0'; k++)
        if (userId[k] == ' ')
            userId[k] = '_';
    printf("\nCustomer ID    : %s\n", userId);
    printf("Account number : %d\n", acc[i].accNo);
    printf("Name           : %s\n", acc[i].name);
    printf("Balance        : %.2f\n", acc[i].balance);
    printf("Loan to pay    : %.2f\n", acc[i].loan);
    printf("Credit card due: %.2f\n", acc[i].creditUsed);
    printf("Scheme amount  : %.2f\n", acc[i].schemeAmount);
}

/* ---------------- deposit and withdraw ---------------- */
void deposit(int i) {
    float amount;
    printf("Enter amount to deposit: ");
    scanf("%f", &amount);
    if (amount <= 0) {
        printf("Invalid amount.\n");
    } else {
        acc[i].balance = acc[i].balance + amount;
        saveTransaction(acc[i].accNo, "DEPOSIT", amount,
                        acc[i].balance);
        saveData();
        printf("Deposited. New balance = %.2f\n", acc[i].balance);
    }
}

void withdraw(int i) {
    float amount;
    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);
    if (amount <= 0) {
        printf("Invalid amount.\n");
    } else if (acc[i].balance - amount < 500) {
        printf("Not possible. Minimum balance 500 must be kept.\n");
    } else {
        acc[i].balance = acc[i].balance - amount;
        saveTransaction(acc[i].accNo, "WITHDRAW", amount,
                        acc[i].balance);
        saveData();
        printf("Withdrawn. New balance = %.2f\n", acc[i].balance);
    }
}

/* ---------------- credit card (limit 10000) ---------------- */
void creditCard(int i) {
    int choice;
    float amount;
    do {
        printf("\n--- CREDIT CARD (limit 10000) ---\n");
        printf("1. Spend using card\n");
        printf("2. Pay card bill\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Available credit = %.2f\n", 10000 - acc[i].creditUsed);
            printf("Enter amount to spend: ");
            scanf("%f", &amount);
            if (amount <= 0 || acc[i].creditUsed + amount > 10000) {
                printf("Not allowed. Limit is 10000.\n");
            } else {
                acc[i].creditUsed = acc[i].creditUsed + amount;
                saveTransaction(acc[i].accNo, "CARD_SPEND", amount,
                                acc[i].balance);
                saveData();
                printf("Done. Bill to pay = %.2f\n", acc[i].creditUsed);
            }
            break;
        case 2:
            printf("Bill to pay = %.2f\n", acc[i].creditUsed);
            printf("Enter amount to pay: ");
            scanf("%f", &amount);
            if (amount <= 0 || amount > acc[i].creditUsed) {
                printf("Invalid amount.\n");
            } else if (acc[i].balance - amount < 500) {
                printf("Not enough balance.\n");
            } else {
                acc[i].balance = acc[i].balance - amount;
                acc[i].creditUsed = acc[i].creditUsed - amount;
                saveTransaction(acc[i].accNo, "CARD_PAYMENT",
                                amount, acc[i].balance);
                saveData();
                printf("Paid. Bill left = %.2f\n", acc[i].creditUsed);
            }
            break;
        case 3:
            break;
        default:
            printf("Wrong choice.\n");
        }
    } while (choice != 3);
}

/* ---------------- loan (10% interest per year) ---------------- */
void loanMenu(int i) {
    int choice, years;
    float amount, total;
    do {
        printf("\n--- LOAN (10%% interest per year) ---\n");
        printf("1. Take a loan\n");
        printf("2. Repay loan\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            if (acc[i].loan > 0) {
                printf("You already have a loan. Repay it first.\n");
            } else {
                printf("Enter loan amount (maximum 50000): ");
                scanf("%f", &amount);
                if (amount <= 0 || amount > 50000) {
                    printf("Loan not allowed.\n");
                } else {
                    printf("Enter number of years: ");
                    scanf("%d", &years);
                    total = amount + (amount * 10 * years) / 100;
                    acc[i].loan = total;
                    acc[i].balance = acc[i].balance + amount;
                    saveTransaction(acc[i].accNo, "LOAN_TAKEN",
                                    amount, acc[i].balance);
                    saveData();
                    printf("Loan given. You must repay %.2f\n", total);
                }
            }
            break;
        case 2:
            printf("Loan to pay = %.2f\n", acc[i].loan);
            printf("Enter amount to repay: ");
            scanf("%f", &amount);
            if (amount <= 0 || amount > acc[i].loan) {
                printf("Invalid amount.\n");
            } else if (acc[i].balance - amount < 500) {
                printf("Not enough balance.\n");
            } else {
                acc[i].balance = acc[i].balance - amount;
                acc[i].loan = acc[i].loan - amount;
                saveTransaction(acc[i].accNo, "LOAN_REPAY", amount,
                                acc[i].balance);
                saveData();
                printf("Paid. Loan left = %.2f\n", acc[i].loan);
            }
            break;
        case 3:
            break;
        default:
            printf("Wrong choice.\n");
        }
    } while (choice != 3);
}

/* ---------------- interest (4% per year on balance) ---------------- */
void interest(int i) {
    int years;
    float amount;
    char ch;
    printf("\nSavings interest rate is 4%% per year.\n");
    printf("Enter number of years: ");
    scanf("%d", &years);
    amount = (acc[i].balance * 4 * years) / 100;
    printf("Interest for %d year(s) = %.2f\n", years, amount);
    printf("Add this interest to your account? (y/n): ");
    scanf(" %c", &ch);
    if (ch == 'y' || ch == 'Y') {
        acc[i].balance = acc[i].balance + amount;
        saveTransaction(acc[i].accNo, "INTEREST", amount,
                        acc[i].balance);
        saveData();
        printf("Interest added. New balance = %.2f\n", acc[i].balance);
    }
}

/* ---------------- schemes ---------------- */
void showSchemes() {
    printf("\nNo.  Scheme                    Interest  Years\n");
    printf("1    Fixed Deposit (1 year)    6%%        1\n");
    printf("2    Fixed Deposit (2 years)   7%%        2\n");
    printf("3    Fixed Deposit (3 years)   8%%        3\n");
}

void schemes(int i) {
    int choice, type, years;
    float amount, rate;
    do {
        printf("\n--- SCHEMES ---\n");
        printf("1. View schemes\n");
        printf("2. Invest in a scheme\n");
        printf("3. Close scheme and take money\n");
        printf("4. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            showSchemes();
            break;
        case 2:
            if (acc[i].schemeAmount > 0) {
                printf("You already have a scheme.\n");
                break;
            }
            showSchemes();
            printf("Choose scheme number: ");
            scanf("%d", &type);
            switch (type) {
            case 1: rate = 6; years = 1; break;
            case 2: rate = 7; years = 2; break;
            case 3: rate = 8; years = 3; break;
            default:
                printf("Wrong scheme.\n");
                continue;
            }
            printf("Enter amount to invest (minimum 1000): ");
            scanf("%f", &amount);
            if (amount < 1000) {
                printf("Minimum is 1000.\n");
            } else if (acc[i].balance - amount < 500) {
                printf("Not enough balance.\n");
            } else {
                acc[i].balance = acc[i].balance - amount;
                acc[i].schemeAmount = amount;
                acc[i].schemeMaturity = amount + (amount * rate * years) / 100;
                saveTransaction(acc[i].accNo, "SCHEME_INVEST",
                                amount, acc[i].balance);
                saveData();
                printf("Invested. After %d year(s) you get %.2f\n", years,
                       acc[i].schemeMaturity);
            }
            break;
        case 3:
            if (acc[i].schemeAmount == 0) {
                printf("You have no scheme.\n");
            } else {
                printf("Scheme completed? (y = get full amount, n = get only your money): ");
                char ch;
                scanf(" %c", &ch);
                if (ch == 'y' || ch == 'Y')
                    amount = acc[i].schemeMaturity;
                else
                    amount = acc[i].schemeAmount;
                acc[i].balance = acc[i].balance + amount;
                acc[i].schemeAmount = 0;
                acc[i].schemeMaturity = 0;
                saveTransaction(acc[i].accNo, "SCHEME_CLOSE",
                                amount, acc[i].balance);
                saveData();
                printf("%.2f added to your account.\n", amount);
            }
            break;
        case 4:
            break;
        default:
            printf("Wrong choice.\n");
        }
    } while (choice != 4);
}

/* ---------------- menu after login ---------------- */
void userMenu(int i) {
    int choice;
    do {
        printf("\n========== ACCOUNT MENU ==========\n");
        showTime();
        printf("1. Check balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Credit card\n");
        printf("5. Loan\n");
        printf("6. Interest\n");
        printf("7. Schemes\n");
        printf("8. Transaction history\n");
        printf("9. Search transactions by word\n");
        printf("10. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1: checkBalance(i); break;
        case 2: deposit(i); break;
        case 3: withdraw(i); break;
        case 4: creditCard(i); break;
        case 5: loanMenu(i); break;
        case 6: interest(i); break;
        case 7: schemes(i); break;
        case 8: showTransactions(acc[i].accNo); break;
        case 9: searchTransactions(acc[i].accNo); break;
        case 10: printf("Logged out.\n"); break;
        default: printf("Wrong choice.\n");
        }
    } while (choice != 10);
}

/* ---------------- main ---------------- */
int main() {
    int choice, index;
    loadData();
    do {
        printf("\n========== WELCOME TO THE BANK ==========\n");
        showTime();
        printf("1. New user (create account)\n");
        printf("2. Existing user (login)\n");
        printf("3. Forgot account number (find using name)\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            createAccount();
            break;
        case 2:
            index = login();
            if (index != -1)
                userMenu(index);
            break;
        case 3:
            findAccountByName();
            break;
        case 4:
            printf("Thank you!\n");
            break;
        default:
            printf("Wrong choice.\n");
        }
    } while (choice != 4);
    return 0;
}
