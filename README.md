# Bank Management System (C)

A console-based banking application written in **C**. Users can create an account, log in with an account number and PIN, and perform everyday banking operations. All data is stored in files, so it is still available after the program is restarted.

> This is a learning project. It is not connected to a real bank and should not be used with real personal or financial data.

## Features

- **Account creation**: automatic account number, 4-digit PIN, ID proof (Aadhaar or PAN) and a minimum opening deposit of 500
- **Secure login**: account number and PIN, with 3 attempts to enter the correct PIN
- **Forgot account number**: find an account number using the customer's name
- **Balance summary**: customer ID, balance, loan due, credit card due and scheme amount
- **Deposit and withdraw**: a minimum balance of 500 is always maintained
- **Credit card**: spending limit of 10,000, with bill payment
- **Loan**: up to 50,000 at 10% simple interest per year, one loan at a time, repayable in parts
- **Savings interest**: 4% per year, optionally added to the balance
- **Fixed deposit schemes**: 1, 2 and 3 years at 6%, 7% and 8% (minimum investment 1,000)
- **Transaction history**: every transaction is stored with date and time
- **Transaction search**: search history by a word such as `LOAN`, `CARD` or `DEPOSIT`

## Concepts Used

Structures, array of structures, unions, functions, `switch` and loops, strings and string functions (`strcpy`, `strcat`, `strcmp`, `strstr`, `strlen`), file handling (binary and text files), pointers, and date and time functions.

## Data Files

| File | Type | Purpose |
|------|------|---------|
| `accounts.dat` | Binary | Stores all customer accounts (written with `fwrite`, read with `fread`) |
| `transactions.txt` | Text | One line per transaction: account number, type, amount, balance, date and time |

These files are created automatically when the program runs.

## How to Run

You need a C compiler such as GCC.

```bash
gcc bank_management.c -o bank
./bank          # on Windows: bank.exe
```

## Business Rules

| Rule | Value |
|------|-------|
| Minimum opening deposit / minimum balance | 500 |
| Credit card limit | 10,000 |
| Maximum loan | 50,000 at 10% simple interest per year |
| Savings interest | 4% per year |
| Minimum scheme investment | 1,000 |
| Maximum accounts | 100 |

## Sample Menu

```
========== WELCOME TO THE BANK ==========
1. New user (create account)
2. Existing user (login)
3. Forgot account number (find using name)
4. Exit
```

After login: check balance, deposit, withdraw, credit card, loan, interest, schemes, transaction history, search transactions, logout.

## Limitations

- PINs and ID details are stored without encryption
- Input is not fully validated (entering letters where a number is expected can cause problems)
- Limited to 100 accounts
- Interest is calculated on request, not automatically over time
- The binary data file may not be portable between different computers or compilers

## Future Improvements

- Encrypt PINs and ID details
- Admin login to manage accounts
- Money transfer between accounts
- Account closing and PIN change
- Graphical or web interface with a database

## Author

Haripritha S P, B.E. Electronics and Communication Engineering, KPR Institute of Engineering and Technology
