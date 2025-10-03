# MyBank - Simple Banking System in C++

## Overview
MyBank is a simple command-line banking system implemented in C++.  
It allows users to create and manage accounts, perform deposits and withdrawals, and persist account data to a file (`My_Bank.txt`).  

This project demonstrates:
- Object-Oriented Programming in C++
- File handling (read/write using operator overloading)
- Use of STL containers (`map` with `unique_ptr`)
- A simple menu-driven console application

---

## Features
- **Open an Account** – Create a new account with first name, last name, and initial balance.
- **Balance Enquiry** – View the balance of a specific account.
- **Deposit** – Deposit money into an account.
- **Withdrawal** – Withdraw money from an account.
- **Close an Account** – Delete an account.
- **Show All Accounts** – Display all existing accounts with balances.
- **Persistent Storage** – All accounts are stored in `My_Bank.txt` and reloaded on startup.

---

## Requirements
- A C++ compiler (g++/clang++)
- Standard C++11 or above

---

## Compilation & Run
To compile and run the program:

```bash
g++ mybank.cpp -o mybank
./mybank
