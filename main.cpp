/*
 * ============================================================
 *         STUDENT MANAGEMENT SYSTEM
 *         Developed by: [Your Name]
 *         Date: April 2026
 *         Description: A console-based app to manage student
 *                      records using file handling in C++
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

// ──────────────────────────────────────────────
//  Student Structure
// ──────────────────────────────────────────────
struct Student {
    int    id;
    string name;
    int    age;
    string department;
    float  gpa;
};

// ──────────────────────────────────────────────
//  Constants
// ──────────────────────────────────────────────
const string DATA_FILE = "students_data.txt";

// ──────────────────────────────────────────────
//  Utility: Clear screen cross-platform
// ──────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ──────────────────────────────────────────────
//  Utility: Print a divider line
// ──────────────────────────────────────────────
void printLine(char ch = '-', int len = 60) {
    cout << string(len, ch) << endl;
}

// ──────────────────────────────────────────────
//  Utility: Print the app banner
// ──────────────────────────────────────────────
void printBanner() {
    clearScreen();
    printLine('=');
    cout << setw(45) << "  STUDENT MANAGEMENT SYSTEM" << endl;
    cout << setw(45) << "     Powered by File Handling & C++" << endl;
    printLine('=');
    cout << endl;
}

// ──────────────────────────────────────────────
//  Utility: Pause and wait for user
// ──────────────────────────────────────────────
void pauseScreen() {
    cout << "\n  Press ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ──────────────────────────────────────────────
//  Utility: Safe integer input
// ──────────────────────────────────────────────
int safeIntInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Invalid input. Please enter a number.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// ──────────────────────────────────────────────
//  Utility: Safe float input
// ──────────────────────────────────────────────
float safeFloatInput(const string& prompt) {
    float value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < 0.0f || value > 10.0f) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Invalid GPA. Enter a value between 0.0 and 10.0.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

// ──────────────────────────────────────────────
//  File: Load all students from file
// ──────────────────────────────────────────────
vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file(DATA_FILE);
    if (!file.is_open()) return students;

    Student s;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string token;

        // Format: id|name|age|department|gpa
        getline(iss, token, '|'); s.id         = stoi(token);
        getline(iss, token, '|'); s.name       = token;
        getline(iss, token, '|'); s.age        = stoi(token);
        getline(iss, token, '|'); s.department = token;
        getline(iss, token, '|'); s.gpa        = stof(token);

        students.push_back(s);
    }

    file.close();
    return students;
}

// ──────────────────────────────────────────────
//  File: Save all students to file
// ──────────────────────────────────────────────
void saveStudents(const vector<Student>& students) {
    ofstream file(DATA_FILE);
    for (const auto& s : students) {
        file << s.id << "|"
             << s.name << "|"
             << s.age << "|"
             << s.department << "|"
             << fixed << setprecision(2) << s.gpa
             << "\n";
    }
    file.close();
}

// ──────────────────────────────────────────────
//  Feature: Display one student row
// ──────────────────────────────────────────────
void printStudentRow(const Student& s) {
    cout << "  | "
         << left  << setw(6)  << s.id
         << "| "  << setw(20) << s.name
         << "| "  << setw(5)  << s.age
         << "| "  << setw(15) << s.department
         << "| "  << setw(6)  << fixed << setprecision(2) << s.gpa
         << " |"  << endl;
}

// ──────────────────────────────────────────────
//  Feature 1: Add a new student
// ──────────────────────────────────────────────
void addStudent() {
    printBanner();
    cout << "  [ ADD NEW STUDENT ]\n";
    printLine();

    vector<Student> students = loadStudents();

    Student s;

    // Auto-generate ID
    int maxId = 1000;
    for (const auto& st : students)
        if (st.id > maxId) maxId = st.id;
    s.id = maxId + 1;

    cout << "  Auto-generated Student ID : " << s.id << endl;

    cout << "  Enter Full Name           : ";
    getline(cin, s.name);

    // Validate name not empty
    if (s.name.empty()) {
        cout << "\n  [!] Name cannot be empty. Returning to menu.\n";
        pauseScreen();
        return;
    }

    s.age        = safeIntInput("  Enter Age                 : ");
    cout << "  Enter Department          : ";
    getline(cin, s.department);
    s.gpa        = safeFloatInput("  Enter GPA (0.0 - 10.0)   : ");

    students.push_back(s);
    saveStudents(students);

    printLine();
    cout << "\n  [✓] Student \"" << s.name << "\" added successfully!\n";
    pauseScreen();
}

// ──────────────────────────────────────────────
//  Feature 2: Display all students
// ──────────────────────────────────────────────
void displayAllStudents() {
    printBanner();
    cout << "  [ ALL STUDENT RECORDS ]\n";
    printLine();

    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "\n  No records found. Please add students first.\n";
        pauseScreen();
        return;
    }

    // Table header
    cout << "  | "
         << left << setw(6)  << "ID"
         << "| "  << setw(20) << "Name"
         << "| "  << setw(5)  << "Age"
         << "| "  << setw(15) << "Department"
         << "| "  << setw(6)  << "GPA"
         << " |"  << endl;
    printLine();

    for (const auto& s : students)
        printStudentRow(s);

    printLine();
    cout << "\n  Total Students: " << students.size() << endl;
    pauseScreen();
}

// ──────────────────────────────────────────────
//  Feature 3: Search student by ID or Name
// ──────────────────────────────────────────────
void searchStudent() {
    printBanner();
    cout << "  [ SEARCH STUDENT ]\n";
    printLine();
    cout << "  1. Search by ID\n";
    cout << "  2. Search by Name\n";
    int choice = safeIntInput("\n  Enter choice: ");

    vector<Student> students = loadStudents();
    bool found = false;

    if (choice == 1) {
        int id = safeIntInput("  Enter Student ID: ");
        for (const auto& s : students) {
            if (s.id == id) {
                printLine();
                cout << "  ID         : " << s.id         << endl;
                cout << "  Name       : " << s.name       << endl;
                cout << "  Age        : " << s.age        << endl;
                cout << "  Department : " << s.department << endl;
                cout << "  GPA        : " << fixed << setprecision(2) << s.gpa << endl;
                printLine();
                found = true;
                break;
            }
        }
    } else if (choice == 2) {
        cout << "  Enter Student Name (partial OK): ";
        string keyword;
        getline(cin, keyword);
        // Convert keyword to lowercase for case-insensitive search
        string lowerKey = keyword;
        transform(lowerKey.begin(), lowerKey.end(), lowerKey.begin(), ::tolower);

        printLine();
        cout << "  Search Results:\n";
        printLine();

        for (const auto& s : students) {
            string lowerName = s.name;
            transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
            if (lowerName.find(lowerKey) != string::npos) {
                printStudentRow(s);
                found = true;
            }
        }
    }

    if (!found)
        cout << "\n  [!] No matching student found.\n";

    pauseScreen();
}

// ──────────────────────────────────────────────
//  Feature 4: Update student record
// ──────────────────────────────────────────────
void updateStudent() {
    printBanner();
    cout << "  [ UPDATE STUDENT RECORD ]\n";
    printLine();

    int id = safeIntInput("  Enter Student ID to update: ");

    vector<Student> students = loadStudents();
    bool found = false;

    for (auto& s : students) {
        if (s.id == id) {
            found = true;
            cout << "\n  Current Record:\n";
            printLine();
            cout << "  Name       : " << s.name       << endl;
            cout << "  Age        : " << s.age        << endl;
            cout << "  Department : " << s.department << endl;
            cout << "  GPA        : " << fixed << setprecision(2) << s.gpa << endl;
            printLine();

            cout << "\n  Enter new details (press ENTER to keep current value):\n\n";

            cout << "  New Name [" << s.name << "]: ";
            string newName;
            getline(cin, newName);
            if (!newName.empty()) s.name = newName;

            string ageStr;
            cout << "  New Age [" << s.age << "]: ";
            getline(cin, ageStr);
            if (!ageStr.empty()) s.age = stoi(ageStr);

            cout << "  New Department [" << s.department << "]: ";
            string newDept;
            getline(cin, newDept);
            if (!newDept.empty()) s.department = newDept;

            string gpaStr;
            cout << "  New GPA [" << s.gpa << "]: ";
            getline(cin, gpaStr);
            if (!gpaStr.empty()) s.gpa = stof(gpaStr);

            break;
        }
    }

    if (!found) {
        cout << "\n  [!] Student with ID " << id << " not found.\n";
    } else {
        saveStudents(students);
        cout << "\n  [✓] Student record updated successfully!\n";
    }

    pauseScreen();
}

// ──────────────────────────────────────────────
//  Feature 5: Delete student record
// ──────────────────────────────────────────────
void deleteStudent() {
    printBanner();
    cout << "  [ DELETE STUDENT RECORD ]\n";
    printLine();

    int id = safeIntInput("  Enter Student ID to delete: ");

    vector<Student> students = loadStudents();
    int originalSize = students.size();

    // Remove student with matching ID
    students.erase(
        remove_if(students.begin(), students.end(),
            [id](const Student& s) { return s.id == id; }),
        students.end()
    );

    if ((int)students.size() == originalSize) {
        cout << "\n  [!] Student with ID " << id << " not found.\n";
    } else {
        saveStudents(students);
        cout << "\n  [✓] Student record deleted successfully!\n";
    }

    pauseScreen();
}

// ──────────────────────────────────────────────
//  Feature 6: Display statistics
// ──────────────────────────────────────────────
void showStats() {
    printBanner();
    cout << "  [ STUDENT STATISTICS ]\n";
    printLine();

    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "\n  No records to analyze.\n";
        pauseScreen();
        return;
    }

    float totalGpa = 0, maxGpa = students[0].gpa, minGpa = students[0].gpa;
    string topStudent = students[0].name;

    for (const auto& s : students) {
        totalGpa += s.gpa;
        if (s.gpa > maxGpa) { maxGpa = s.gpa; topStudent = s.name; }
        if (s.gpa < minGpa) { minGpa = s.gpa; }
    }

    float avgGpa = totalGpa / students.size();

    cout << "  Total Students  : " << students.size()  << endl;
    cout << "  Average GPA     : " << fixed << setprecision(2) << avgGpa    << endl;
    cout << "  Highest GPA     : " << fixed << setprecision(2) << maxGpa    << "  (" << topStudent << ")" << endl;
    cout << "  Lowest GPA      : " << fixed << setprecision(2) << minGpa    << endl;
    printLine();

    pauseScreen();
}

// ──────────────────────────────────────────────
//  Main Menu
// ──────────────────────────────────────────────
void showMenu() {
    printBanner();
    cout << "  MAIN MENU\n";
    printLine();
    cout << "  1.  Add New Student\n";
    cout << "  2.  Display All Students\n";
    cout << "  3.  Search Student\n";
    cout << "  4.  Update Student Record\n";
    cout << "  5.  Delete Student Record\n";
    cout << "  6.  View Statistics\n";
    cout << "  0.  Exit\n";
    printLine();
}

// ──────────────────────────────────────────────
//  Entry Point
// ──────────────────────────────────────────────
int main() {
    int choice = -1;

    while (choice != 0) {
        showMenu();
        choice = safeIntInput("  Enter your choice: ");

        switch (choice) {
            case 1: addStudent();        break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent();     break;
            case 4: updateStudent();     break;
            case 5: deleteStudent();     break;
            case 6: showStats();         break;
            case 0:
                printBanner();
                cout << "  Thank you for using Student Management System!\n";
                cout << "  Goodbye! 👋\n\n";
                break;
            default:
                cout << "\n  [!] Invalid choice. Please select from the menu.\n";
                pauseScreen();
        }
    }

    return 0;
}