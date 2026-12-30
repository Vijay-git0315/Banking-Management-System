# Banking Management System

A menu-driven console application developed in C for the Vector Institute Embedded Systems course project.

## Student Details
- **Student:** Vijay Madikar
- **Vector ID:** V26OE1V5
- **Institute:** Vector Institute
- **Course:** Embedded Systems
- **Language:** C
- **Project type:** Software-only console application

## Project Overview
The Banking Management System demonstrates basic bank-account management and transaction processing. It stores account information and transaction records in a local binary file named `customersDetails.dat`.

## Features
- Create a customer account
- Update customer details
- Delete/deactivate an account after authentication and confirmation
- View an individual account's details
- Deposit money
- Withdraw money with balance validation
- View all active accounts
- View transaction history
- Save and load account records between program runs

## Software Requirements
- GCC or another compatible C compiler
- Windows, Linux, or macOS
- Terminal / Command Prompt / PowerShell

## Compile and Run

### Windows (GCC / PowerShell)
```powershell
gcc -std=c11 -Wall -Wextra -pedantic banking_management_system.c -o banking_management_system.exe
.\banking_management_system.exe
```

### Linux / macOS
```bash
gcc -std=c11 -Wall -Wextra -pedantic banking_management_system.c -o banking_management_system
./banking_management_system
```

The application creates or updates `customersDetails.dat` in the current working directory. Keep this data file with the program if you want to retain the sample accounts created during execution.

## Main Menu
1. Create New Account
2. Update Account Details
3. Delete Account
4. View An Account's Details
5. Deposit Money
6. Withdraw Money
7. View All Account Details
8. Transaction History
9. Save The Account Details
0. Exit

## Testing Before Submission
Run the program and verify the following using your own test data:
- Create an account and note the generated account number and PIN.
- View account details using the correct credentials and try an incorrect PIN.
- Deposit a positive amount; verify the balance and transaction history.
- Withdraw an amount within the balance and try an amount greater than the balance.
- Update account details and view all active accounts.
- Restart the program and verify that saved account data is loaded.
- Test account deletion only with a disposable test account.

Capture genuine screenshots of the program output and add them to an `images/` folder if your mentor requests evidence. Do not use fabricated screenshots.

## Limitations
This is an educational demonstration, not a production banking system. It uses local binary-file storage and basic four-digit PIN authentication. PINs are not encrypted or hashed, and the application does not provide production-grade security or online banking functionality.

## Project Files
- `banking_management_system.c` — editable C source code
- `Project_Report.pdf` — project documentation
- `Source_Code_Reference.pdf` — formatted source-code reference
