# CyberGuard

A C++ GUI based cybersecurity tool for checking password strength, generating strong passwords, and detecting suspicious files.

## Authors (Group Members)

1. Syed Alamdar Ali Kazmi - Enrollment: 01-135262-047
2. Abdul Rafay Abbasi - Enrollment: 01-135262-095

Program: BS IT
Course: Computer Programming (CP)
Project: CyberGuard

## Features

1. Password Strength Checker - Checks length, uppercase, lowercase, digits, and special characters. It also detects common passwords and estimates password entropy.
2. Password Generator - Generates a random strong password of length 8 to 30.
3. Suspicious File Checker - Detects dangerous files like .exe, .bat, .scr, .cmd, .vbs, .msi, .jar, and .ps1, and also detects double extension tricks like photo.jpg.exe.
4. Report System - Every check is saved in CyberGuard_Report.txt with date and time.

## System Architecture

![CyberGuard System Architecture](architecture.png)

The user interacts with the main menu. The main menu connects to three modules: Password Strength Checker, Password Generator, and Suspicious File Checker. All modules send their results to the Report System, which saves them in CyberGuard_Report.txt.

## C++ Concepts Used

- Variables, Constants, and Data Types
- Operators and Type Casting
- If-Else and Switch Style Menu Handling
- For Loop, While Loop, Do-While Loop, and For-Each Loop
- Break and Continue
- Arrays and Multi-Dimensional Arrays
- Functions, Pass by Value, and Pass by Reference
- Recursion
- Lambda Function
- Enumeration
- Structures
- Pointers and Pointer Arithmetic
- Macros and Inline Function
- Exception Handling
- File Handling using ifstream and ofstream
- Random Number Generation
- Mathematical Functions using cmath

## How to Run

1. Open CyberGuard.sln in Visual Studio.
2. Press Ctrl + F5 to run.
3. Choose an option from the menu:
   - 1 - Check Password
   - 2 - Generate Password
   - 3 - Check File
   - 4 - View Reports
   - 5 - Exit

## Security Note

Real passwords are never stored in the report file. Only the result is saved. Generated passwords are also not stored for security reasons.

## Project Links

- GitHub Repository: https://github.com/Syedalamdaralikazmi/CyberGuard
- LinkedIn Video: To be added
