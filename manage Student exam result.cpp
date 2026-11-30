=====================================================================================
   LANGUAGE       : C++
=====================================================================================*/
/* PURPOSE:
This program manages student exam results. It stores student
details, uses a 2D array (within struct) for marks, calculates
averages using pointers, finds the top student, and saves data to file.

==========================================================
PSEUDOCODE:
==========================================================

START

Create array of Student
Set count = 0

Load data from file

Show welcome message

Repeat until user exits:

    Show menu
    Get user choice

    If choice 1:
        Add student and marks

    If choice 2:
        Display all students

    If choice 3:
        Calculate averages using pointer

    If choice 4:
        Find top student

    If choice 5:
        Update student mark

    If choice 6:
        Save data and exit

    Pause after each operation

END

==========================================================
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// =============================
struct Student {
    int id;
    string name;
    float marks[6]; // Internal array to store 6 distinct subject marks
};

// =============================
void welcome();
void menu();
void line();
void pause();

void addStudent(Student st[], int &count);
void displayStudents(Student st[], int count);
void calculateAverage(Student st[], int count);
void topStudent(Student st[], int count);
void updateMarks(Student st[], int count);

void saveFile(Student st[], int count);
void loadFile(Student st[], int &count);

// =============================
int main() {
    Student st[100];
    int count = 0;
    int choice;

    loadFile(st, count); // Pull stored data from results.txt on startup
    welcome();

    do {
        menu();

        cout << "Enter choice: ";
        cin >> choice;

        // Input guard to prevent infinite loops if non-integer data is entered
        while (cin.fail()) {
            cout << "Invalid! Enter number: ";
            cin.clear();
            cin.ignore(1000, '\n');
            cin >> choice;
        }

        switch (choice) {
            case 1: addStudent(st, count); pause(); break;
            case 2: displayStudents(st, count); pause(); break;
            case 3: calculateAverage(st, count); pause(); break;
            case 4: topStudent(st, count); pause(); break;
            case 5: updateMarks(st, count); pause(); break;
            case 6: saveFile(st, count); cout << "\nSaved successfully. Goodbye!\n"; break;
            default: cout << "Invalid choice!\n"; pause();
        }

    } while (choice != 6);

    return 0;
}

// =============================
void welcome() {
    cout << "=========================================================\n";
    cout << "        WELCOME EXAM RESULT PROCESSING SYSTEM\n";
    cout << "=========================================================\n";
    cout << "Manage academic records, calculate statistics, and save data.\n";
}

// =============================
void menu() {
    cout << "\n--------------- MENU ---------------\n";
    cout << "1. Add New Student\n";
    cout << "2. Display Students\n";
    cout << "3. Calculate Averages\n";
    cout << "4. Top Student\n";
    cout << "5. Update Student Marks\n";
    cout << "6. Save and Exit\n";
    cout << "------------------------------------\n";
}

void line() {
    cout << "------------------------------------\n";
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(1000, '\n');
    cin.get();
}

// =============================
void addStudent(Student st[], int &count) {
    line();
    cout << "ADD NEW STUDENT\n";
    line();

    cout << "Enter ID: ";
    while (!(cin >> st[count].id)) {
        cout << "Invalid ID! Enter number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, st[count].name);

    string subjects[6] = {
        "FUNDAMENTAL PROGRAMMING", "APPLIED MATHEMATICS II",
        "BASIC WRITING SKILL", "TECHNICAL DRAWING",
        "EMERGING TECHNOLOGY", "CIVIC AND ETHICAL EDUCATION"
    };

    // Populate the 1D array within the struct for each student
    for (int i = 0; i < 6; i++) {
        cout << subjects[i] << ": ";
        while (!(cin >> st[count].marks[i]) || st[count].marks[i] < 0 || st[count].marks[i] > 100) {
            cout << "Invalid! Enter mark (0-100): ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    count++;
    cout << "\nStudent added successfully!\n";
}

// =============================
void displayStudents(Student st[], int count) {
    if (count == 0) {
        cout << "No student records found.\n";
        return;
    }

    string subjects[6] = {
        "PROG", "MATH", "WRIT", "DRAW", "TECH", "CIVI"
    };

    line();
    cout << "STUDENT LIST & MARKS\n";
    line();

    for (int i = 0; i < count; i++) {
        cout << "ID: " << st[i].id << " | Name: " << st[i].name << endl;
        for (int j = 0; j < 6; j++) {
            cout << subjects[j] << ": " << st[i].marks[j] << "  ";
        }
        cout << endl;
        line();
    }
}

// =============================
// POINTER CALCULATIONS
// =============================
void calculateAverage(Student st[], int count) {
    if (count == 0) {
        cout << "No data available.\n";
        return;
    }

    float classTotal = 0;

    for (int i = 0; i < count; i++) {
        float sum = 0;

        // Pointer 'ptr' targets the beginning of the marks array for the current student
        for (int j = 0; j < 6; j++) {
            float *ptr = &st[i].marks[j];
            sum += *ptr; // Dereferencing to retrieve mark value
        }

        float avg = sum / 6;
        classTotal += avg;

        cout << left << setw(15) << st[i].name << " Average: " << fixed << setprecision(2) << avg << endl;
    }

    cout << "\nOverall Class Average: " << fixed << setprecision(2) << classTotal / count << endl;
}

// =============================
void topStudent(Student st[], int count) {
    if (count == 0) {
        cout << "No data available.\n";
        return;
    }

    float highestAvg = -1;
    int index = 0;

    for (int i = 0; i < count; i++) {
        float sum = 0;
        for (int j = 0; j < 6; j++) {
            sum += st[i].marks[j];
        }
        float avg = sum / 6;

        // Compare current student average to the highest recorded average
        if (avg > highestAvg) {
            highestAvg = avg;
            index = i;
        }
    }

    line();
    cout << "TOP PERFORMING STUDENT\n";
    line();
    cout << "Name   : " << st[index].name << endl;
    cout << "Average: " << highestAvg << "%" << endl;
}

// =============================
void updateMarks(Student st[], int count) {
    int searchId;
    bool found = false;

    cout << "Enter Student ID to update: ";
    cin >> searchId;

    for (int i = 0; i < count; i++) {
        if (st[i].id == searchId) {
            cout << "Updating marks for: " << st[i].name << endl;
            for (int j = 0; j < 6; j++) {
                cout << "Subject " << (j+1) << " (Current: " << st[i].marks[j] << "): ";
                while (!(cin >> st[i].marks[j]) || st[i].marks[j] < 0 || st[i].marks[j] > 100) {
                    cout << "Invalid! Enter 0-100: ";
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
            }
            cout << "Update complete.\n";
            found = true;
            break;
        }
    }

    if (!found) cout << "ID " << searchId << " not found!\n";
}

// =============================
// FILE MANAGEMENT (PERSISTENCE)
// =============================
void saveFile(Student st[], int count) {
    ofstream file("results.txt");

    for (int i = 0; i < count; i++) {
        file << "Student_Record_" << (i + 1) << endl;
        file << "ID: " << st[i].id << endl;
        file << "Name: " << st[i].name << endl;
        file << "Detailed_Marks:" << endl;
        for (int j = 0; j < 6; j++) {
            file << "Subj_" << j << ": " << st[i].marks[j] << endl;
        }
        file << "-------------------" << endl;
    }
    file.close();
}

void loadFile(Student st[], int &count) {
    ifstream file("results.txt");

    if (!file) {
        count = 0;
        return;
    }

    count = 0;
    string word;

    // Pattern-based reading: skips label strings and loads raw data into the struct array
    while (file >> word) { // Reads "Student_Record_X"
        file >> word; // Reads "ID:"
        file >> st[count].id;

        file >> word; // Reads "Name:"
        file.ignore();
        getline(file, st[count].name);

        file >> word; // Reads "Detailed_Marks:"
        for (int j = 0; j < 6; j++) {
            file >> word; // Reads "Subj_X:"
            file >> st[count].marks[j];
        }

        file.ignore();
        string skip;
        getline(file, skip); // Clears visual divider line
        count++;
    }
    file.close();
}
