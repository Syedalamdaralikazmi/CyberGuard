// ============================================
// Project: CyberGuard
// Course: Computer Programming (CP)
// Group Members:
// 1. Syed Alamdar Ali Kazmi (01-135262-047)
// 2. Abdul Rafay Abbasi (01-135262-095)
// Program: BS IT
// ============================================
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

// ------------------------------------------------------------
//  CYBER GUARD - Password Checker, Generator & File Checker
// ------------------------------------------------------------

#define LINE "============================"   // [Lec 20] MACRO
#define MAX_HISTORY 50                       // [Lec 20] MACRO constant

int totalChecks = 0;            // [Lec 12] GLOBAL variable (visible everywhere)
const int MIN_LENGTH = 8;       // [Lec 5, 12] constant + global scope

// [Lec 9] ENUMERATION
enum Menu { CHECK_PASSWORD = 1, GENERATE_PASSWORD, CHECK_FILE, VIEW_REPORT, EXIT };
enum Strength { WEAK, MEDIUM, STRONG };

// [Lec 17, 18] Named STRUCT
struct Report {
    string type;
    string input;
    string result;
    int length;
};

// [Lec 20] INLINE function
inline bool isSpecialChar(char c) {
    return !((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'));
}

// [Lec 28] PASS BY VALUE: the original string is not changed
string toLower(string s) {
    for (int i = 0; i < (int)s.length(); i++)       // [Lec 12] type casting
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = (char)(s[i] + 32);
    return s;
}

// [Lec 23-26] POINTERS: values are modified through dereferencing
void countTypes(string password, int* upper, int* lower, int* digit, int* special) {
    if (upper == NULL || lower == NULL || digit == NULL || special == NULL)   // NULL pointer check
        return;

    *upper = 0; *lower = 0; *digit = 0; *special = 0;

    for (char c : password) {                        // [Lec 7] FOR EACH loop
        if (c >= 'A' && c <= 'Z')      (*upper)++;
        else if (c >= 'a' && c <= 'z') (*lower)++;
        else if (c >= '0' && c <= '9') (*digit)++;
        else if (isSpecialChar(c))     (*special)++;
    }
}

// ---------- Feature 1: Password strength ----------

bool isCommonPassword(string password) {
    string common[8] = { "password", "12345678", "123456789", "qwerty123",
                        "admin123", "iloveyou", "welcome1", "abc12345" };   // [Lec 10] array
    string p = toLower(password);
    for (int i = 0; i < 8; i++)
        if (p == common[i])
            return true;
    return false;
}

// [Lec 28] PASS BY REFERENCE: Report &r is changed inside the function
Strength checkPassword(string password, Report& r) {
    int upper, lower, digit, special;
    countTypes(password, &upper, &lower, &digit, &special);   // passing addresses

    int len = password.length();
    int score = 0;
    if (len >= MIN_LENGTH) score++;
    if (len >= 12)         score++;
    if (upper > 0)   score++;
    if (lower > 0)   score++;
    if (digit > 0)   score++;
    if (special > 0) score++;

    Strength result;
    if (isCommonPassword(password) || len < 6) result = WEAK;
    else if (score >= 6)                        result = STRONG;
    else if (score >= 4)                        result = MEDIUM;
    else                                        result = WEAK;

    string names[3] = { "Weak", "Medium", "Strong" };

    // SECURITY: the real password is never stored in the report
    r.type = "Password Check";
    r.input = "Hidden";
    r.length = len;
    r.result = names[result];

    // [Lec 6, 13] CMATH: entropy = length * log2(pool size)
    int pool = 0;
    if (upper > 0)   pool += 26;
    if (lower > 0)   pool += 26;
    if (digit > 0)   pool += 10;
    if (special > 0) pool += 10;
    double bits = (double)len * (log((double)pool) / log(2.0));   // [Lec 12] casting
    cout << "Estimated entropy: " << (int)bits << " bits" << endl;

    return result;
}

void showSuggestions(string password) {
    int upper, lower, digit, special;
    countTypes(password, &upper, &lower, &digit, &special);

    cout << "Suggestions:\n";
    if (isCommonPassword(password))       cout << " - This is a very common password, avoid it.\n";
    if ((int)password.length() < 12)      cout << " - Use at least 12 characters.\n";
    if (upper == 0)   cout << " - Add an uppercase letter (A-Z).\n";
    if (lower == 0)   cout << " - Add a lowercase letter (a-z).\n";
    if (digit == 0)   cout << " - Add a digit (0-9).\n";
    if (special == 0) cout << " - Add a special character (@ # $ %).\n";
}

// ---------- Feature 2: Password generator ----------

// [Lec 13] Random number with range
int getRandom(int min, int max) {
    return min + rand() % (max - min + 1);
}

// [Lec 14] RECURSION: builds the password one character at a time
string randomChars(string chars, int length) {
    if (length == 0)                       // base case
        return "";
    return chars[getRandom(0, (int)chars.length() - 1)] + randomChars(chars, length - 1);
}

string generatePassword(int length) {
    string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789@#$%&*!?";
    string pass;
    int upper, lower, digit, special;

    do {                                   // [Lec 7] DO-WHILE: repeat until all types exist
        pass = randomChars(chars, length);
        countTypes(pass, &upper, &lower, &digit, &special);
    } while (upper == 0 || lower == 0 || digit == 0 || special == 0);

    return pass;
}

// [Lec 21] EXCEPTION HANDLING + INPUT VALIDATION
int readLength() {
    int len;
    cout << "Enter password length (8-30): ";
    cin >> len;
    if (cin.fail()) {
        cin.clear();                       // CIN METHODS
        cin.ignore(1000, '\n');
        throw "Please enter numbers only!";
    }
    cin.ignore(1000, '\n');
    if (len < MIN_LENGTH || len > 30)
        throw len;
    return len;
}

// ---------- Feature 3: Suspicious file checker ----------

string checkFile(string fileName, Report& r) {
    // [Lec 10] MULTI-DIMENSIONAL ARRAY: extension + description
    string badExt[8][2] = {
        {".exe", "Executable program"},
        {".bat", "Batch script"},
        {".scr", "Screen saver (can hide malware)"},
        {".cmd", "Command script"},
        {".vbs", "VBScript file"},
        {".msi", "Installer package"},
        {".jar", "Java program"},
        {".ps1", "PowerShell script"}
    };
    string docExt[5] = { ".pdf", ".doc", ".docx", ".jpg", ".png" };

    string name = toLower(fileName);
    string result = "Safe";

    // find the LAST dot
    int dot = -1;
    for (int i = (int)name.length() - 1; i >= 0; i--) {
        if (name[i] == '.') {
            dot = i;
            break;                         // [Lec 8] BREAK
        }
    }

    if (dot == -1) {
        result = "No extension found. Be careful!";
    }
    else {
        string ext = name.substr(dot);

        for (int i = 0; i < 8; i++) {
            if (ext != badExt[i][0])
                continue;                  // [Lec 8] CONTINUE

            result = "Warning! " + badExt[i][1] + " (" + ext + ")";   // concatenation

            // Double extension trick, e.g. photo.jpg.exe
            string rest = name.substr(0, dot);
            for (int k = 0; k < 5; k++) {
                int pos = (int)rest.length() - (int)docExt[k].length();
                if (pos >= 0 && rest.substr(pos) == docExt[k])
                    result = "DANGER! Double extension (" + docExt[k] + ext + ") - likely malware.";
            }
            break;
        }
    }

    r.type = "File Check";
    r.input = fileName;
    r.length = 0;
    r.result = result;
    return result;
}

// ---------- Report: file writing / reading ----------

// [Lec 22] FILE WRITE
void saveToFile(Report r) {
    ofstream file("CyberGuard_Report.txt", ios::app);
    if (!file.is_open()) {
        cout << "Error: could not save the report!" << endl;
        return;
    }
    time_t now = time(0);
    file << "Type: " << r.type << " | Input: " << r.input;
    if (r.length > 0)
        file << " (length " << r.length << ")";
    file << " | Result: " << r.result << " | Time: " << ctime(&now);   // ctime adds newline
    file.close();

    totalChecks++;                         // changing the global variable
    cout << "Report saved in CyberGuard_Report.txt" << endl;
}

// [Lec 22] FILE READ
void viewReport() {
    ifstream file("CyberGuard_Report.txt");
    if (!file.is_open()) {
        cout << "\nNo report found yet." << endl;
        return;
    }
    string line;
    cout << "\n------ Saved Reports ------\n";
    while (getline(file, line)) {
        if (line == "")
            continue;
        cout << line << endl;
    }
    cout << "---------------------------\n";
    file.close();
}

// [Lec 24-26] Pointer to an ARRAY of structs (pointer arithmetic)
void showSummary(Report* arr, int n) {
    int weakPasswords = 0, badFiles = 0;
    for (int i = 0; i < n; i++) {
        if ((arr + i)->type == "Password Check" && (arr + i)->result == "Weak")
            weakPasswords++;
        if ((arr + i)->type == "File Check" && (arr + i)->result != "Safe")
            badFiles++;
    }
    cout << "Checks done this session : " << totalChecks << endl;
    cout << "Weak passwords found     : " << weakPasswords << endl;
    cout << "Suspicious files found   : " << badFiles << endl;
}

// [Lec 21] Safe menu input
int getChoice() {
    int choice;
    cout << "\nEnter your choice: ";
    cin >> choice;
    if (cin.eof())
        return EXIT;                       // input closed -> exit
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    cin.ignore(1000, '\n');
    return choice;
}

// ---------- Main ----------

int main() {
    srand(time(0));                        // [Lec 13] seed once only

    // [Lec 11] LAMBDA function
    auto printTitle = [](string text) {
        cout << "\n" << LINE << "\n  " << text << "\n" << LINE << endl;
        };

    // [Lec 18] one struct type, multiple variables
    Report lastReport, history[MAX_HISTORY];
    int historyCount = 0;
    int choice;
    string password, fileName;

    printTitle("CYBER GUARD");

    do {
        cout << "\n1. Password Strength Checker\n";
        cout << "2. Password Generator\n";
        cout << "3. Suspicious File Checker\n";
        cout << "4. View Saved Reports\n";
        cout << "5. Exit\n";

        choice = getChoice();

        if (choice == CHECK_PASSWORD) {
            cout << "\nEnter your password: ";
            getline(cin, password);
            if (password == "") {
                cout << "Password cannot be empty!" << endl;
            }
            else {
                Strength s = checkPassword(password, lastReport);
                cout << "Password Strength: " << lastReport.result << endl;
                if (s != STRONG)
                    showSuggestions(password);
                saveToFile(lastReport);
                if (historyCount < MAX_HISTORY)
                    history[historyCount++] = lastReport;
            }
        }
        else if (choice == GENERATE_PASSWORD) {
            try {                                       // [Lec 21] try / catch
                int len = readLength();
                string newPass = generatePassword(len);
                cout << "Generated Strong Password: " << newPass << endl;
                cout << "(Copy it now - it is NOT saved for security reasons.)" << endl;

                lastReport.type = "Password Generated";
                lastReport.input = "-";
                lastReport.length = len;
                lastReport.result = "Generated (not stored)";
                saveToFile(lastReport);
                if (historyCount < MAX_HISTORY)
                    history[historyCount++] = lastReport;
            }
            catch (const char* msg) {
                cout << "Error: " << msg << endl;
            }
            catch (int bad) {
                cout << "Error: " << bad << " is out of range (8-30)." << endl;
            }
        }
        else if (choice == CHECK_FILE) {
            cout << "\nEnter file name with extension: ";
            getline(cin, fileName);
            if (fileName == "") {
                cout << "File name cannot be empty!" << endl;
            }
            else {
                string res = checkFile(fileName, lastReport);
                cout << "Result: " << res << endl;
                saveToFile(lastReport);
                if (historyCount < MAX_HISTORY)
                    history[historyCount++] = lastReport;
            }
        }
        else if (choice == VIEW_REPORT) {
            viewReport();
        }
        else if (choice == EXIT) {
            printTitle("SESSION SUMMARY");
            showSummary(history, historyCount);     // array name = pointer
            cout << "\nThank you for using Cyber Guard!" << endl;
        }
        else {
            cout << "Invalid choice! Please try again." << endl;
        }

    } while (choice != EXIT);

    return 0;
}