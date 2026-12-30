#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_ACCOUNTS 100
#define MAX_TX 100
#define DATA_FILE "customersDetails.dat"

typedef struct {
    long long id;
    char type[12];
    double amount;
    double balance_after;
    char datetime[24];
} Transaction;

typedef struct {
    char name[60], address[120], phone[20], email[60], dob[16];
    char account_type[16];
    char pin[5];
    long long account_no;
    double balance;
    char opening_date[16];
    int tx_count;
    Transaction tx[MAX_TX];
    int active;
} Account;

static Account accounts[MAX_ACCOUNTS];
static int account_count = 0;
static long long next_tx_id = 100000001;

void trim_newline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}
void read_line(const char *prompt, char *out, size_t size) {
    printf("%s", prompt);
    if (fgets(out, (int)size, stdin) == NULL) {
        out[0] = '\0';
        return;
    }
    trim_newline(out);
}
int read_int(const char *prompt) {
    char buf[64], *end;
    long value;
    for (;;) {
        read_line(prompt, buf, sizeof(buf));
        value = strtol(buf, &end, 10);
        while (isspace((unsigned char)*end)) end++;
        if (buf[0] && *end == '\0') return (int)value;
        puts("Please enter a valid number.");
    }
}
double read_amount(const char *prompt) {
    char buf[64], *end;
    double value;
    for (;;) {
        read_line(prompt, buf, sizeof(buf));
        value = strtod(buf, &end);
        while (isspace((unsigned char)*end)) end++;
        if (buf[0] && *end == '\0' && value > 0) return value;
        puts("Enter an amount greater than zero.");
    }
}
void today(char *out, size_t n) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(out, n, "%d/%m/%Y", t);
}
void timestamp(char *out, size_t n) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(out, n, "%d/%m/%Y %H:%M:%S", t);
}
void save_data(void) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (!fp) {
        puts("Error: Could not save data.");
        return;
    }
    fwrite(&account_count, sizeof(account_count), 1, fp);
    fwrite(&next_tx_id, sizeof(next_tx_id), 1, fp);
    fwrite(accounts, sizeof(Account), (size_t)account_count, fp);
    fclose(fp);
    puts("Account data saved successfully.");
}
void load_data(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return;
    if (fread(&account_count, sizeof(account_count), 1, fp) != 1 ||
        account_count < 0 || account_count > MAX_ACCOUNTS) {
        account_count = 0;
        fclose(fp);
        return;
    }
    if (fread(&next_tx_id, sizeof(next_tx_id), 1, fp) != 1) next_tx_id = 100000001;
    if (fread(accounts, sizeof(Account), (size_t)account_count, fp) != (size_t)account_count)
        account_count = 0;
    fclose(fp);
}
int find_account(long long number) {
    for (int i = 0; i < account_count; i++)
        if (accounts[i].active && accounts[i].account_no == number) return i;
    return -1;
}
long long read_account_number(void) {
    char buf[64], *end;
    long long n;
    for (;;) {
        read_line("Enter 16-digit account number: ", buf, sizeof(buf));
        n = strtoll(buf, &end, 10);
        if (buf[0] && *end == '\0' && n >= 1000000000000000LL && n <= 9999999999999999LL)
            return n;
        puts("Invalid account number.");
    }
}
int authenticate(void) {
    long long number = read_account_number();
    int i = find_account(number);
    if (i < 0) {
        puts("Account not found.");
        return -1;
    }
    char pin[32];
    read_line("Enter 4-digit PIN: ", pin, sizeof(pin));
    if (strcmp(pin, accounts[i].pin) != 0) {
        puts("Authentication failed: incorrect PIN.");
        return -1;
    }
    return i;
}
void add_transaction(Account *a, const char *type, double amount) {
    if (a->tx_count >= MAX_TX) {
        for (int j = 1; j < MAX_TX; j++) a->tx[j-1] = a->tx[j];
        a->tx_count = MAX_TX - 1;
    }
    Transaction *t = &a->tx[a->tx_count++];
    t->id = next_tx_id++;
    snprintf(t->type, sizeof(t->type), "%s", type);
    t->amount = amount;
    t->balance_after = a->balance;
    timestamp(t->datetime, sizeof(t->datetime));
}
void show_account(const Account *a) {
    printf("\n--- ACCOUNT DETAILS ---\n");
    printf("Account number : %016lld\n", a->account_no);
    printf("Customer name : %s\n", a->name);
    printf("Account type    : %s\n", a->account_type);
    printf("Balance         : %.2f\n", a->balance);
    printf("Date of birth : %s\n", a->dob);
    printf("Phone           : %s\n", a->phone);
    printf("Email           : %s\n", a->email);
    printf("Address         : %s\n", a->address);
    printf("Opening date    : %s\n", a->opening_date);
    puts("PIN             : ****");
}
void create_account(void) {
    if (account_count >= MAX_ACCOUNTS) {
        puts("Account storage is full.");
        return;
    }
    Account a;
    memset(&a, 0, sizeof(a));
    puts("\n--- CREATE NEW ACCOUNT ---");
    read_line("Customer name: ", a.name, sizeof(a.name));
    read_line("Residential address: ", a.address, sizeof(a.address));
    read_line("Contact number: ", a.phone, sizeof(a.phone));
    read_line("Email address: ", a.email, sizeof(a.email));
    read_line("Date of birth (DD/MM/YYYY): ", a.dob, sizeof(a.dob));
    int type;
    do {
         type = read_int("Account type (1-Savings, 2-Current): ");
         if (type != 1 && type != 2) puts("Choose 1 or 2.");
    } while (type != 1 && type != 2);
    strcpy(a.account_type, type == 1 ? "Savings" : "Current");
    char pin[32];
    do {
         read_line("Create a 4-digit PIN: ", pin, sizeof(pin));
         if (strlen(pin) != 4 || !isdigit((unsigned char)pin[0]) ||
             !isdigit((unsigned char)pin[1]) || !isdigit((unsigned char)pin[2]) ||
             !isdigit((unsigned char)pin[3])) puts("PIN must contain exactly 4 digits.");
    } while (strlen(pin) != 4 || !isdigit((unsigned char)pin[0]) ||
              !isdigit((unsigned char)pin[1]) || !isdigit((unsigned char)pin[2]) ||
              !isdigit((unsigned char)pin[3]));
    strcpy(a.pin, pin);
    a.account_no = 1000000000000000LL + (long long)time(NULL) * 100 + account_count;
    while (find_account(a.account_no) >= 0) a.account_no++;
    a.balance = 2000.0;
    a.active = 1;
    today(a.opening_date, sizeof(a.opening_date));
    account_count++;
    accounts[account_count - 1] = a;
    add_transaction(&accounts[account_count - 1], "Opening", 2000.0);
    save_data();
    printf("\nAccount created successfully!\nAccount number: %016lld\nPIN: %s\n", a.account_no, a.pin);
    puts("Opening balance: 2000.00");
}
void update_account(void) {
    int i = authenticate();
    if (i < 0) return;
    Account *a = &accounts[i];
    int choice;
    do {
         puts("\n--- UPDATE ACCOUNT MENU ---");
         puts("1. Update customer name\n2. Update address\n3. Update phone number");
        puts("4. Update email\n5. Update date of birth\n6. Update account type\n0. Return");
         choice = read_int("Choose: ");
        switch (choice) {
            case 1: read_line("New name: ", a->name, sizeof(a->name)); break;
            case 2: read_line("New address: ", a->address, sizeof(a->address)); break;
            case 3: read_line("New phone: ", a->phone, sizeof(a->phone)); break;
            case 4: read_line("New email: ", a->email, sizeof(a->email)); break;
            case 5: read_line("New DOB (DD/MM/YYYY): ", a->dob, sizeof(a->dob)); break;
            case 6: {
                 int t = read_int("1-Savings, 2-Current: ");
                 if (t == 1) strcpy(a->account_type, "Savings");
                 else if (t == 2) strcpy(a->account_type, "Current");
                 else puts("Invalid account type.");
                 break;
            }
            case 0: break;
            default: puts("Invalid option.");
        }
    } while (choice != 0);
    save_data();
}
void delete_account(void) {
    int i = authenticate();
    if (i < 0) return;
    show_account(&accounts[i]);
    char confirm[8];
    read_line("Confirm deletion? (Y/N): ", confirm, sizeof(confirm));
    if (toupper((unsigned char)confirm[0]) == 'Y') {
        accounts[i].active = 0;
        accounts[i].tx_count = 0;
        save_data();
        puts("Account deleted.");
    } else puts("Deletion cancelled.");
}
void view_account(void) {
    int i = authenticate();
    if (i >= 0) show_account(&accounts[i]);
}
void deposit_money(void) {
    int i = authenticate();
    if (i < 0) return;
    double amount = read_amount("Enter deposit amount: ");
    accounts[i].balance += amount;
    add_transaction(&accounts[i], "Deposit", amount);
    save_data();
    printf("Deposit successful. New balance: %.2f\n", accounts[i].balance);
}
void withdraw_money(void) {
    int i = authenticate();
    if (i < 0) return;
    double amount = read_amount("Enter withdrawal amount: ");
    if (amount > accounts[i].balance) {
        puts("Insufficient balance.");
        return;
    }
    accounts[i].balance -= amount;
    add_transaction(&accounts[i], "Withdrawal", amount);
    save_data();
    printf("Withdrawal successful. Remaining balance: %.2f\n", accounts[i].balance);
}
void list_accounts(void) {
    puts("\n--- ALL ACTIVE ACCOUNTS ---");
    int found = 0;
    for (int i = 0; i < account_count; i++) {
        if (accounts[i].active) {
            printf("%016lld | %-24s | %-8s | %.2f | %s\n",
                    accounts[i].account_no, accounts[i].name,
                    accounts[i].account_type, accounts[i].balance, accounts[i].phone);
            found = 1;
        }
    }
    if (!found) puts("No active accounts.");
}
void transaction_history(void) {
    int i = authenticate();
    if (i < 0) return;
    Account *a = &accounts[i];
    puts("\n--- TRANSACTION HISTORY ---");
    if (a->tx_count == 0) { puts("No transactions found."); return; }
    printf("%-12s %-12s %-12s %-14s %s\n", "ID", "Type", "Amount", "Balance", "Date & Time");
    for (int j = 0; j < a->tx_count; j++)
        printf("%-12lld %-12s %-12.2f %-14.2f %s\n",
                a->tx[j].id, a->tx[j].type, a->tx[j].amount,
                a->tx[j].balance_after, a->tx[j].datetime);
}
void print_menu(void) {
    puts("\n====================================");
    puts("       BANKING MANAGEMENT SYSTEM");
    puts("====================================");
    puts("1. Create New Account");
    puts("2. Update Account Details");
    puts("3. Delete Account");
    puts("4. View An Account's Details");
    puts("5. Deposit Money");
    puts("6. Withdraw Money");
    puts("7. View All Account Details");
    puts("8. Transaction History");
    puts("9. Save The Account Details");
    puts("0. Exit");
    puts("====================================");
}
int main(void) {
    load_data();
    puts("Welcome to C Banking Management System");
    for (;;) {
        print_menu();
        int choice = read_int("Enter your choice: ");
        switch (choice) {
            case 1: create_account(); break;
            case 2: update_account(); break;
            case 3: delete_account(); break;
            case 4: view_account(); break;
            case 5: deposit_money(); break;
            case 6: withdraw_money(); break;
            case 7: list_accounts(); break;
            case 8: transaction_history(); break;
            case 9: save_data(); break;
            case 0: save_data(); puts("Thank you for using the Banking Management System."); return 0;
            default: puts("Invalid menu option. Try again.");
        }
    }
}
