#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

// ================= STUDENT CLASS =================

class Student {
public:
    string indexNumber;
    string name;

    Student(string idx, string nm) : indexNumber(idx), name(nm) {}
};

vector<Student> students;

// ================= FILE OPERATIONS =================

void saveStudents() {
    ofstream outFile("students.csv");
    outFile << "IndexNumber,Name\n";

    for (const Student& s : students) {
        outFile << s.indexNumber << "," << s.name << "\n";
    }

    outFile.close();
}

void loadStudents() {
    ifstream inFile("students.csv");
    if (!inFile.is_open()) return;

    string line;
    getline(inFile, line); // Skip header

    while (getline(inFile, line)) {
        stringstream ss(line);
        string index, name;

        getline(ss, index, ',');
        getline(ss, name);

        students.push_back(Student(index, name));
    }

    inFile.close();
}

// ================= STUDENT MANAGEMENT =================

void registerStudent() {
    string index, name;

    cout << "Enter Index Number: ";
    cin >> index;
    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, name);

    students.emplace_back(index, name);
    saveStudents();

    cout << "Student Registered Successfully!\n";
}

void displayStudents() {
    if (students.empty()) {
        cout << "No students registered.\n";
        return;
    }

    for (const Student& s : students) {
        cout << "Index: " << s.indexNumber
             << " | Name: " << s.name << endl;
    }
}

void findStudent() {
    string index;
    cout << "Enter Index Number to Search: ";
    cin >> index;

    for (const Student& s : students) {
        if (s.indexNumber == index) {
            cout << "Found: " << s.name << endl;
            return;
        }
    }

    cout << "Student not found.\n";
}

// ================= SESSION MANAGEMENT =================

void createSession() {
    string courseCode, date;

    cout << "Enter Course Code: ";
    cin >> courseCode;

    cout << "Enter Date (YYYY_MM_DD): ";
    cin >> date;

    string filename = "session_" + courseCode + "_" + date + ".csv";

    ofstream outFile(filename);
    outFile << "IndexNumber,Name,Status\n";

    for (const Student& s : students) {
        outFile << s.indexNumber << ","
                << s.name << ",Absent\n";
    }

    outFile.close();
    cout << "Session created successfully!\n";
}

void markAttendance() {
    string filename;

    cout << "Enter session file name (e.g., session_EEE227_2026_02_24.csv): ";
    cin >> filename;

    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cout << "Session file not found.\n";
        return;
    }

    vector<string> lines;
    string line;

    getline(inFile, line); // header
    lines.push_back(line);

    while (getline(inFile, line)) {
        lines.push_back(line);
    }

    inFile.close();

    for (size_t i = 1; i < lines.size(); i++) {
        stringstream ss(lines[i]);
        string index, name, status;

        getline(ss, index, ',');
        getline(ss, name, ',');
        getline(ss, status);

        cout << "Mark attendance for " << name
             << " (P=Present, L=Late, A=Absent): ";

        char option;
        cin >> option;

        if (option == 'P' || option == 'p')
            status = "Present";
        else if (option == 'L' || option == 'l')
            status = "Late";
        else
            status = "Absent";

        lines[i] = index + "," + name + "," + status;
    }

    ofstream outFile(filename);
    for (const string& l : lines) {
        outFile << l << "\n";
    }

    outFile.close();

    cout << "Attendance Updated Successfully!\n";
}

void viewSessionReport() {
    string filename;

    cout << "Enter session file name: ";
    cin >> filename;

    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cout << "File not found.\n";
        return;
    }

    string line;
    int present = 0, late = 0, absent = 0;

    getline(inFile, line); // header
    cout << line << endl;

    while (getline(inFile, line)) {
        cout << line << endl;

        if (line.find("Present") != string::npos)
            present++;
        else if (line.find("Late") != string::npos)
            late++;
        else
            absent++;
    }

    inFile.close();

    cout << "\nSummary:\n";
    cout << "Present: " << present << endl;
    cout << "Late: " << late << endl;
    cout << "Absent: " << absent << endl;
}

// ================= MAIN MENU =================

void showMenu() {
    int choice;

    do {
        cout << "\n DIGITAL ATTENDANCE SYSTEM\n";
        cout << "\n ===================================\n";
        cout << "1. Register Student\n";
        cout << "2. View Students\n";
        cout << "3. Search Student\n";
        cout << "4. Create Session\n";
        cout << "5. Mark Attendance\n";
        cout << "6. View Session Report\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: registerStudent(); break;
            case 2: displayStudents(); break;
            case 3: findStudent(); break;
            case 4: createSession(); break;
            case 5: markAttendance(); break;
            case 6: viewSessionReport(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

// ================= MAIN FUNCTION =================

int main() {
    loadStudents();
    showMenu();
    return 0;
}