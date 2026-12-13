# 🛡️ CyberGuard

A C++ GUI based cybersecurity tool for checking password strength, generating strong passwords, and detecting suspicious files.

![CyberGuard GUI](gui.png)

## 👥 Authors (Group Members)

1. Syed Alamdar Ali Kazmi - Enrollment: 01-135262-047
2. Abdul Rafay Abbasi - Enrollment: 01-135262-095

Program: BS IT
Course: Computer Programming (CP)
Project: CyberGuard

## ✨ Features

- **Password Strength Checker** - Checks length, uppercase, lowercase, digits, and special characters. It also detects common passwords and estimates password entropy.
- **Password Generator** - Generates a random strong password of length 8 to 30.
- **Suspicious File Checker** - Detects dangerous files like exe, bat, scr, cmd, vbs, msi, jar, and ps1, and also detects double extension tricks like photo.jpg.exe.
- **Report System** - Every check is saved in CyberGuard_Report.txt with date and time.
- **Summary + HTML Report** - Shows total checks, weak passwords, and dangerous files, and creates a CyberGuard_Report.html file that opens in the browser.

## 🗂️ System Architecture

![CyberGuard System Architecture](architecture.png)

The user interacts with the main menu. The main menu connects to three modules: Password Strength Checker, Password Generator, and Suspicious File Checker. All modules send their results to the Report System, which saves them in CyberGuard_Report.txt.

## 💻 C++ Concepts Used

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
- Windows GUI using Win32 API (windows.h)

## ▶️ How to Run

1. Open CyberGuard.C++.slnx in Visual Studio.
2. Press Ctrl + F5 to run.
3. The CyberGuard window will open. Use the buttons:
   - Check Password
   - Generate Password
   - Check File
   - View Saved Reports
   - Summary + HTML Report

## 🔐 Security Note

Real passwords are never stored in the report file. Only the result is saved. Generated passwords are also not stored for security reasons.
