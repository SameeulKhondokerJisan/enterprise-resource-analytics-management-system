# Enterprise Resource & Analytics Management System (ERAMS)

[![CI](https://github.com/SameeulKhondokerJisan/enterprise-resource-analytics-management-system/actions/workflows/ci.yml/badge.svg)](https://github.com/SameeulKhondokerJisan/enterprise-resource-analytics-management-system/actions/workflows/ci.yml)

## Overview
The Enterprise Resource & Analytics Management System (ERAMS) is a console-based enterprise management application written in C. The system integrates employee management, payroll processing, inventory tracking, sales operations, and analytics into a single platform.

It also includes authentication, logging, and file-based storage to simulate a simplified enterprise resource planning system.

## Features

### Authentication System
- Admin login with username and password
- Passwords stored as djb2 hashes (a simple teaching hash, not secure for real credentials)
- Automatic administrator initialization

### Employee Management
- Add employee records
- View employee information
- Store department, salary, attendance, and performance data

### Payroll Processing
- Automatic salary calculation
- Performance-based bonuses
- Attendance-based incentives
- Tax deduction simulation

### Inventory Management
- Add inventory items
- View inventory records
- Automatic low-stock alerts based on reorder level

### Sales Processing
- Process item sales
- Automatically update inventory after sales
- Record transactions with timestamps

### Sales Analytics
The system analyzes transaction data and generates statistical insights including:

- Total number of transactions
- Average sale value
- Variance
- Standard deviation

### Activity Logging
System operations are logged including:

- User login
- Employee additions
- Inventory updates
- Sales transactions
- Analytics generation
- System exit

## Technologies Used
- C Programming Language
- Standard C Libraries
- File-based persistent storage

## System Data Files

| File | Purpose |
|-----|-----|
| users.dat | Authentication records |
| employees.dat | Employee data |
| inventory.dat | Inventory records |
| sales.dat | Sales transaction records |
| logs.txt | System activity logs |

## Build and run

Needs a C compiler (gcc or clang) and make.

```bash
make            # builds ./erams_enterprise with -std=c11 -Wall -Wextra -Wpedantic
./erams_enterprise
make test       # smoke test: wrong password, invalid menu input, normal exit, CRLF input, overlong entry
```

Without make: `gcc -std=c11 -O2 erams_enterprise.c -o erams_enterprise -lm`. The program creates its `.dat` data files and its log file on first run.

Every entry is read as a whole line and checked, so typing a letter where a number is expected asks again instead of looping forever. An entry longer than its field is refused and asked for again instead of being cut short, and input with Windows line endings works. GitHub Actions builds the program with gcc and clang, with warnings treated as errors, and runs the smoke test on every push and pull request.

## Project Report

Design and feature walkthrough: [docs/ERAMS-project-report.pdf](docs/ERAMS-project-report.pdf)

## Default Admin Login

Created automatically on first run.

Username: admin  
Password: admin123

The password is stored as a djb2 hash, which is fine for a classroom exercise but not for real accounts; change the default password before using the program with real data.

## Program Menu

1. Add Employee  
2. View Employees  
3. Payroll Report  
4. Add Item  
5. View Inventory  
6. Create Sale  
7. Sales Analytics  
8. Exit  

## Learning Objectives

This project demonstrates:

- Enterprise resource management concepts
- File handling in C
- Payroll computation systems
- Inventory management
- Sales processing
- Statistical analytics
- Console-based enterprise applications

## Author
Jisan
