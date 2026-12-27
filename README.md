# Stock Market Trading Application

A console-based C++ stock trading application developed as an object-oriented programming project.

## Features

- Create and manage trading accounts
- Login and view account information
- Deposit money into a wallet
- View available stocks
- Buy and sell stocks
- View account transactions
- Review recent account activity
- Search transactions by ID
- View all accounts

## Requirements

- A C++17-compatible compiler, such as GCC/G++
- Windows PowerShell or another terminal

## Build and Run

From the project directory:

```powershell
cd D:\University_Projects\Stock_Market
g++ -std=c++17 OOP_Project.cpp -o OOP_Project.exe
.\OOP_Project.exe
```

Alternatively, compile with warnings enabled:

```powershell
g++ -std=c++17 -Wall -Wextra OOP_Project.cpp -o OOP_Project.exe
```

## Usage

Start the program and select an option from the main menu. Create an account and log in before using account, deposit, trading, or transaction features.

The available menu options include:

1. Create Account
2. Login
3. View Account Info
4. Deposit Money
5. View Stocks
6. Buy Stock
7. Sell Stock
8. View My Transactions
9. View Recent Activity
10. Search Transaction by ID
11. View All Accounts
12. Exit

## Project File

- `OOP_Project.cpp` - Application source code

Compiled `.exe` files should not normally be committed to Git. If you have not already done so, add `*.exe` to `.gitignore`.
