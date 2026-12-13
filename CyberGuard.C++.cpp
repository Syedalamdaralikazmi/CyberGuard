// ============================================
// Project: CyberGuard
// Course: Computer Programming (CP)
// Group Members:
// 1. Syed Alamdar Ali Kazmi (01-135262-047)
// 2. Abdul Rafay Abbasi (01-135262-095)
// Program: BS IT
// ============================================
#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

// ------------------------------------------------------------
//  CYBER GUARD - Password Checker, Generator & File Checker
//  GUI based version: buttons call the same C++ functions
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

// GUI controls
HWND txtPassword, txtLength, txtFile, txtResult;
Report history[MAX_HISTORY];    // [Lec 18] array of structs
int historyCount = 0;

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
    if (upper == NULL || lower == NULL || digit == NULL || special == NULL)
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

// [Lec 28] PASS BY REFERENCE: Report &r and entropy are changed inside
Strength checkPassword(string password, Report& r, double& bits) {
    int upper, lower, digit, special;
    countTypes(password, &upper, &lower, &digit, &special);

    int len = (int)password.length();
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
    bits = (pool > 0) ? (double)len * (log((double)pool) / log(2.0)) : 0;
    return result;
}

string getSuggestions(string password) {
    int upper, lower, digit, special;
    countTypes(password, &upper, &lower, &digit, &special);
    string s = "Suggestions:\r\n";
    if (isCommonPassword(password))       s += " - This is a very common password, avoid it.\r\n";
    if ((int)password.length() < 12)      s += " - Use at least 12 characters.\r\n";
    if (upper == 0)   s += " - Add an uppercase letter (A-Z).\r\n";
    if (lower == 0)   s += " - Add a lowercase letter (a-z).\r\n";
    if (digit == 0)   s += " - Add a digit (0-9).\r\n";
    if (special == 0) s += " - Add a special character (@ # $ %).\r\n";
    return s;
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
    do {                                   // [Lec 7] DO-WHILE
        pass = randomChars(chars, length);
        countTypes(pass, &upper, &lower, &digit, &special);
    } while (upper == 0 || lower == 0 || digit == 0 || special == 0);
    return pass;
}

// [Lec 21] EXCEPTION HANDLING + INPUT VALIDATION
int readLength(string text) {
    if (text == "") throw "Please enter numbers only!";
    for (char c : text)
        if (c < '0' || c > '9') throw "Please enter numbers only!";
    int len = stoi(text);
    if (len < MIN_LENGTH || len > 30) throw len;
    return len;
}

// ---------- Feature 3: Suspicious file checker ----------
string checkFile(string fileName, Report& r) {
    // [Lec 10] MULTI-DIMENSIONAL ARRAY: extension + description
    string badExt[8][2] = {
        {".exe", "Executable program"}, {".bat", "Batch script"},
        {".scr", "Screen saver (can hide malware)"}, {".cmd", "Command script"},
        {".vbs", "VBScript file"}, {".msi", "Installer package"},
        {".jar", "Java program"}, {".ps1", "PowerShell script"}
    };
    string docExt[5] = { ".pdf", ".doc", ".docx", ".jpg", ".png" };
    string name = toLower(fileName);
    string result = "Safe";

    int dot = -1;
    for (int i = (int)name.length() - 1; i >= 0; i--) {
        if (name[i] == '.') { dot = i; break; }    // [Lec 8] BREAK
    }

    if (dot == -1) {
        result = "No extension found. Be careful!";
    }
    else {
        string ext = name.substr(dot);
        for (int i = 0; i < 8; i++) {
            if (ext != badExt[i][0]) continue;     // [Lec 8] CONTINUE
            result = "Warning! " + badExt[i][1] + " (" + ext + ")";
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
bool saveToFile(Report r) {
    ofstream file("CyberGuard_Report.txt", ios::app);
    if (!file.is_open()) return false;
    time_t now = time(0);
    file << "Type: " << r.type << " | Input: " << r.input;
    if (r.length > 0) file << " (length " << r.length << ")";
    file << " | Result: " << r.result << " | Time: " << ctime(&now);
    file.close();
    totalChecks++;
    if (historyCount < MAX_HISTORY) history[historyCount++] = r;
    return true;
}

// [Lec 22] FILE WRITE - HTML report is created using ofstream
void makeHTMLReport(Report* arr, int n) {
    ofstream html("CyberGuard.html");
    if (!html.is_open()) return;
    html << "<html><head><title>CyberGuard</title><style>";
    html << "body{font-family:Arial; background:#0f172a; color:white; text-align:center; padding:40px;}";
    html << ".box{background:white; color:black; padding:30px; border-radius:15px; width:550px; margin:auto;}";
    html << "h1{color:#16a34a;} table{width:100%; border-collapse:collapse; margin-top:20px;}";
    html << "th,td{border:1px solid #ddd; padding:10px; text-align:left;} th{background:#16a34a; color:white;}";
    html << "</style></head><body><div class='box'>";
    html << "<h1>CyberGuard</h1><p>Password Checker | Generator | File Checker</p>";
    html << "<p><b>Syed Alamdar Ali Kazmi (01-135262-047)</b></p>";
    html << "<p><b>Abdul Rafay Abbasi (01-135262-095)</b></p>";
    html << "<table><tr><th>Type</th><th>Input</th><th>Result</th></tr>";
    for (int i = 0; i < n; i++)   // [Lec 24-26] pointer arithmetic
        html << "<tr><td>" << (arr + i)->type << "</td><td>" << (arr + i)->input
        << "</td><td>" << (arr + i)->result << "</td></tr>";
    html << "</table><p>Total Checks: <b>" << totalChecks << "</b></p>";
    html << "</div></body></html>";
    html.close();
}

// [Lec 22] FILE READ
string viewReport() {
    ifstream file("CyberGuard_Report.txt");
    if (!file.is_open()) return "No report found yet.";
    string line, all = "------ Saved Reports ------\r\n";
    while (getline(file, line)) {
        if (line == "") continue;
        all += line + "\r\n";
    }
    file.close();
    return all;
}

// [Lec 24-26] Pointer to an ARRAY of structs (pointer arithmetic)
string showSummary(Report* arr, int n) {
    int weakPasswords = 0, badFiles = 0;
    for (int i = 0; i < n; i++) {
        if ((arr + i)->type == "Password Check" && (arr + i)->result == "Weak") weakPasswords++;
        if ((arr + i)->type == "File Check" && (arr + i)->result != "Safe") badFiles++;
    }
    return "SESSION SUMMARY\r\nChecks done this session: " + to_string(totalChecks)
        + "\r\nWeak passwords found: " + to_string(weakPasswords)
        + "\r\nSuspicious files found: " + to_string(badFiles)
        + "\r\n\r\nHTML report created: CyberGuard.html";
}

// ---------- GUI helpers ----------
string getText(HWND box) {
    char buffer[512];
    GetWindowTextA(box, buffer, 512);
    return string(buffer);
}
void showResult(string text) { SetWindowTextA(txtResult, text.c_str()); }

// ---------- GUI: button clicks call the C++ functions above ----------
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);
        Report lastReport;

        if (id == CHECK_PASSWORD) {
            string password = getText(txtPassword);
            if (password == "") { showResult("Password cannot be empty!"); return 0; }
            double bits;
            Strength s = checkPassword(password, lastReport, bits);
            string out = "Password Strength: " + lastReport.result
                + "\r\nEstimated entropy: " + to_string((int)bits) + " bits\r\n";
            if (s != STRONG) out += "\r\n" + getSuggestions(password);
            out += saveToFile(lastReport) ? "\r\nReport saved in CyberGuard_Report.txt"
                : "\r\nError: could not save the report!";
            showResult(out);
        }
        else if (id == GENERATE_PASSWORD) {
            try {                                       // [Lec 21] try / catch
                int len = readLength(getText(txtLength));
                string newPass = generatePassword(len);
                SetWindowTextA(txtPassword, newPass.c_str());
                lastReport.type = "Password Generated";
                lastReport.input = "-";
                lastReport.length = len;
                lastReport.result = "Generated (not stored)";
                saveToFile(lastReport);
                showResult("Generated Strong Password: " + newPass
                    + "\r\n(Copy it now - it is NOT saved for security reasons.)");
            }
            catch (const char* m) { showResult(string("Error: ") + m); }
            catch (int bad) { showResult("Error: " + to_string(bad) + " is out of range (8-30)."); }
        }
        else if (id == CHECK_FILE) {
            string fileName = getText(txtFile);
            if (fileName == "") { showResult("File name cannot be empty!"); return 0; }
            string res = checkFile(fileName, lastReport);
            saveToFile(lastReport);
            showResult("Result: " + res + "\r\nReport saved in CyberGuard_Report.txt");
        }
        else if (id == VIEW_REPORT) {
            showResult(viewReport());
        }
        else if (id == EXIT) {
            makeHTMLReport(history, historyCount);
            showResult(showSummary(history, historyCount));
            system("start CyberGuard.html");
        }
    }
    if (msg == WM_DESTROY) PostQuitMessage(0);
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int main() {
    srand((unsigned)time(0));                        // [Lec 13] seed once only
    ShowWindow(GetConsoleWindow(), SW_HIDE);         // hide console, show GUI only

    // [Lec 11] LAMBDA function: creates a label on the window
    auto makeLabel = [](HWND parent, const char* text, int x, int y, int w, int h) {
        return CreateWindowA("STATIC", text, WS_CHILD | WS_VISIBLE,
            x, y, w, h, parent, NULL, NULL, NULL);
        };

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "CyberGuardWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("CyberGuardWindow", "CyberGuard",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 620, 640, NULL, NULL, wc.hInstance, NULL);

    HFONT titleFont = CreateFontA(36, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, "Arial");
    HFONT normalFont = CreateFontA(18, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, "Arial");

    HWND title = makeLabel(hwnd, "CyberGuard", 20, 15, 560, 45);
    SendMessage(title, WM_SETFONT, (WPARAM)titleFont, TRUE);
    makeLabel(hwnd, "Syed Alamdar Ali Kazmi (01-135262-047)", 20, 65, 560, 25);
    makeLabel(hwnd, "Abdul Rafay Abbasi (01-135262-095)", 20, 90, 560, 25);

    makeLabel(hwnd, "Enter Password:", 20, 130, 200, 25);
    txtPassword = CreateWindowA("EDIT", "", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        20, 158, 560, 32, hwnd, NULL, NULL, NULL);

    CreateWindowA("BUTTON", "Check Password", WS_CHILD | WS_VISIBLE,
        20, 200, 270, 40, hwnd, (HMENU)CHECK_PASSWORD, NULL, NULL);
    CreateWindowA("BUTTON", "Generate Password", WS_CHILD | WS_VISIBLE,
        310, 200, 270, 40, hwnd, (HMENU)GENERATE_PASSWORD, NULL, NULL);

    makeLabel(hwnd, "Password Length (8-30):", 20, 252, 230, 25);
    txtLength = CreateWindowA("EDIT", "12", WS_CHILD | WS_VISIBLE | WS_BORDER,
        255, 250, 80, 30, hwnd, NULL, NULL, NULL);

    makeLabel(hwnd, "Enter File Name (e.g. photo.jpg.exe):", 20, 295, 400, 25);
    txtFile = CreateWindowA("EDIT", "", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
        20, 323, 560, 32, hwnd, NULL, NULL, NULL);
    CreateWindowA("BUTTON", "Check File", WS_CHILD | WS_VISIBLE,
        20, 365, 560, 40, hwnd, (HMENU)CHECK_FILE, NULL, NULL);

    CreateWindowA("BUTTON", "View Saved Reports", WS_CHILD | WS_VISIBLE,
        20, 415, 270, 38, hwnd, (HMENU)VIEW_REPORT, NULL, NULL);
    CreateWindowA("BUTTON", "Summary + HTML Report", WS_CHILD | WS_VISIBLE,
        310, 415, 270, 38, hwnd, (HMENU)EXIT, NULL, NULL);

    txtResult = CreateWindowA("EDIT", "Result will appear here...",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
        20, 465, 560, 125, hwnd, NULL, NULL, NULL);

    // Apply the same font to every control
    EnumChildWindows(hwnd, [](HWND child, LPARAM font) -> BOOL {
        SendMessage(child, WM_SETFONT, font, TRUE);
        return TRUE;
        }, (LPARAM)normalFont);
    SendMessage(title, WM_SETFONT, (WPARAM)titleFont, TRUE);

    ShowWindow(hwnd, SW_SHOW);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}