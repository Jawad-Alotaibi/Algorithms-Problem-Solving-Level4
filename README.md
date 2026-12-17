# Algorithms & Problem Solving - Level 4

This repository contains C++ solutions for **Course 8: Algorithms & Problem Solving - Level 4** from [Programming Advices](https://programmingadvices.com/).

It progresses from date and calendar problems to a complete console-based **Bank System** with client management, transactions, user accounts, authentication, and permission-based authorization.

## Course Coverage

### Date and Time Problems

The exercises cover date calculations and calendar operations, including:

- Leap years
- Number of days, hours, minutes, and seconds in a year or month
- Day names and calendar printing
- Dates relative to the beginning of a year
- Date comparison
- Date differences and age calculation
- Adding and subtracting days, weeks, months, years, decades, centuries, and millennia
- End-of-week, end-of-month, and end-of-year calculations
- Vacation calculations that exclude weekends
- Period length and overlapping-period checks
- Number-to-text conversion

### Bank System

The final project extends the earlier bank exercises with a login system and role-based permissions.

**Client management**

- Display all clients
- Add a new client
- Update client information
- Delete a client
- Find a client by account number

**Transactions**

- Deposit funds
- Withdraw funds
- Calculate and display total balances

**User management**

- List users
- Add users
- Update users
- Delete users
- Find users

**Security and access**

- Username and password login
- Logout
- Permission flags for individual operations
- Access-denied screen for unauthorized actions

## Repository Structure

```text
.
├── BankSystem/
│   ├── BankSystem.cpp
│   ├── clients.txt
│   └── users.txt
├── HeaderFiles/
│   ├── BankLibrary.h
│   ├── DateLibrary.h
│   ├── FileLibrary.h
│   ├── MatrixLibrary.h
│   ├── MyInputLibrary.h
│   ├── MyOutputLibrary.h
│   ├── RandomNumbersLibrary.h
│   └── StringLibrary.h
├── Problems/
│   └── Problem01.cpp ... Problem65.cpp
└── README.md
```

## Reusable Libraries

The header files act as small reusable libraries:

- `DateLibrary.h` - Date, calendar, age, vacation, and period operations
- `MyInputLibrary.h` - Input and validation helpers
- `MyOutputLibrary.h` - Console output helpers
- `StringLibrary.h` - String splitting and manipulation
- `FileLibrary.h` - Text-file loading and saving
- `BankLibrary.h` - Earlier bank-system implementation helpers
- `MatrixLibrary.h` - Matrix operations
- `RandomNumbersLibrary.h` - Random number utilities

## Running the Bank System

Run the application from the `BankSystem` directory because it reads `clients.txt` and `users.txt` through relative paths.

```bash
cd BankSystem
g++ BankSystem.cpp -o BankSystem
./BankSystem
```

The application starts at the login screen. Demo users are stored in `BankSystem/users.txt`.

> This project is a learning exercise. User credentials and client records are stored in plain text and are not suitable for production use.

## Running a Course Exercise

Compile an exercise from the repository root:

```bash
g++ Problems/Problem57.cpp -o Problem57
./Problem57
```

Replace `Problem57.cpp` with the exercise you want to run.

## Technologies and Concepts

- C++
- Structures and enums
- Functions and namespaces
- Standard Template Library
- Vectors
- File input and output
- Console menus
- Input validation
- CRUD operations
- Authentication
- Bitwise permission flags
- Reusable header libraries

## Data Format

Records are separated using `#//#`.

**Client example**

```text
A100#//#1234#//#Client Name#//#123456789#//#1000.500000
```

**User example**

```text
username#//#password#//#permissions
```

The permission value is a bitwise combination of the system's available permissions. `-1` represents full access.

## Learning Goals

- Practice problem decomposition
- Build reusable C++ libraries
- Work with dates and periods
- Improve experience with structures, vectors, enums, and functions
- Implement console application menus
- Use text files for persistence
- Apply CRUD operations
- Combine authentication with permission-based authorization
- Progress from small exercises to a complete project

## Author

**Jawad Alotaibi**

- GitHub: [Jawad-Alotaibi](https://github.com/Jawad-Alotaibi)

## Course Credit

Exercises and project concepts are based on the [Programming Advices](https://programmingadvices.com/) and Abo Hadhoud **Algorithms & Problem Solving - Level 4** course.
