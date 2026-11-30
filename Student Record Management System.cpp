/*========================================================
         STUDENT RECORD MANAGEMENT SYSTEM
==========================================================

PURPOSE:
This program is used to manage student records.
It allows the user to:
- Add new students
- Display all students
- Update GPA using pointers
- Calculate GPA statistics (average, highest, lowest)
- Save and load data from a file

DATA STRUCTURE USED:
- struct (Student)
- array of structures

FILE HANDLING:
- Reads student data from "students.txt"
- Writes updated data back to file

==========================================================/*
***********************************************************
PSEUDOCODE
----------------------------------------------------------

START

1. Declare an array of Student structures
2. Declare variable 'count' to store number of students
3. Load student data from file into the array

4. Display welcome message to the user

5. REPEAT
    a. Display menu options:
        - Add student
        - Display students
        - Update GPA
        - Show statistics
        - Save and Exit

    b. Ask user to enter choice

    c. IF input is invalid (not a number)
        - Clear input
        - Ask again

    d. Use selection (switch or if):

        CASE 1: Add Student
            - Ask user to enter ID
            - Validate that ID is numeric
            - Ask user to enter Name
            - Ask user to enter Department
            - Ask user to enter GPA
            - Validate GPA is between 0 and 4
            - Store data in array
            - Increase count

        CASE 2: Display Students
            - IF count is 0
                - Show "No students found"
            - ELSE
                - Display all students in table format

        CASE 3: Update GPA
            - Ask user for student ID
            - Search student in array
            - IF found
                - Use pointer to access GPA
                - Show current GPA
                - Ask for new GPA
                - Validate GPA (0–4)
                - Update value
            - ELSE
                - Show "Student not found"

        CASE 4: Statistics
            - IF count is 0
                - Show "No data"
            - ELSE
                - Calculate sum of GPA
                - Find highest GPA
                - Find lowest GPA
                - Compute average
                - Display results

        CASE 5: Save and Exit
            - Open file
            - Write all student data in readable format
            - Close file
            - Exit program

        DEFAULT:
            - Show "Invalid choice"

6. UNTIL user selects Exit

END
==========================================================
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// =============================
// STRUCTURE FOR STUDENT
// =============================
struct Student {
    int id;
    string name;
    string department;
    float gpa;
};

// =============================
// FUNCTION PROTOTYPES
// =============================
void welcome();
void menu();
void line();
void pause();

void addStudent(Student students[], int &count);
void displayStudents(Student students[], int count);
void updateGPA(Student students[], int count);
void statistics(Student students[], int count);

void saveFile(Student students[], int count);
void loadFile(Student students[], int &count);

// =============================
// MAIN FUNCTION
// =============================
int main() {
    Student students[100];
    int count = 0;
    int choice;

    loadFile(students, count); // Load existing data from file
    welcome();

    do {
        menu();

        cout << "Enter your choice: ";
        cin >> choice;

        // Handle invalid (non-numeric) input
        while (cin.fail()) {
            cout << "Invalid input! Enter a number: ";
            cin.clear();                 // reset error state
            cin.ignore(1000, '\n');      // discard bad input
            cin >> choice;
        }

        // Branching logic to execute user requested operations
        switch (choice) {
            case 1:
                addStudent(students, count);
                pause();
                break;

            case 2:
                displayStudents(students, count);
                pause();
                break;

            case 3:
                updateGPA(students, count);
                pause();
                break;

            case 4:
                statistics(students, count);
                pause();
                break;

            case 5:
                saveFile(students, count); // Save before exit
                cout << "\nData saved successfully. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5); // Continue loop until user chooses option 5

    return 0;
}

// =============================
// WELCOME SCREEN
// =============================
void welcome() {
    cout << "***********************************************\n";
    cout << "*                                             *\n";
    cout << "*       STUDENT RECORD MANAGEMENT SYSTEM      *\n";
    cout << "*                                             *\n";
    cout << "***********************************************\n";
    cout << "This system helps you manage student records.\n";
    cout << "You can add, update, display and analyze GPA.\n";
}

// =============================
// MENU DISPLAY
// =============================
void menu() {
    cout << "\n=====================================\n";
    cout << "                MENU                  \n";
    cout << "=====================================\n";
    cout << "1. Add New Student\n";
    cout << "2. Display Students\n";
    cout << "3. Update GPA\n";
    cout << "4. GPA Statistics\n";
    cout << "5. Save and Exit\n";
    cout << "=====================================\n";
}

void line() {
    cout << "-------------------------------------\n";
}

void pause() {
    cout << "\nPress any key to continue...";
    cin.ignore();
    cin.get();  // wait for user
}

// =============================
// ADD STUDENT
// =============================
void addStudent(Student students[], int &count) {
    line();
    cout << "         ADD NEW STUDENT\n";
    line();

    // Validate numeric ID using a validation loop
    cout << "Enter ID (numbers only): ";
    while (!(cin >> students[count].id)) {
        cout << "Invalid input! Enter numeric ID: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cin.ignore(); // clear newline before getline

    cout << "Enter Name: ";
    getline(cin, students[count].name);

    cout << "Enter Department: ";
    getline(cin, students[count].department);

    // Validate GPA range (0 - 4) with a conditional loop
    cout << "Enter GPA (0 - 4): ";
    while (!(cin >> students[count].gpa) || students[count].gpa < 0 || students[count].gpa > 4) {
        cout << "Invalid GPA! Enter between 0 and 4: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    count++; // increase total students
    cout << "\nStudent added successfully!\n";
}

// =============================
// DISPLAY STUDENTS
// =============================
void displayStudents(Student students[], int count) {
    line();
    cout << "         STUDENT LIST\n";
    line();

    if (count == 0) {
        cout << "No students found.\n";
        return;
    }

    // Table format output
    cout << left << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(20) << "Department"
         << setw(10) << "GPA" << endl;

    line();

    // Loop through the student array and print each member's details
    for (int i = 0; i < count; i++) {
        cout << left << setw(10) << students[i].id
             << setw(25) << students[i].name
             << setw(20) << students[i].department
             << setw(10) << fixed << setprecision(2) << students[i].gpa
             << endl;
    }

    line();
    cout << "Total Students: " << count << endl;
}

// =============================
// UPDATE GPA USING POINTER
// =============================
void updateGPA(Student students[], int count) {
    int id;
    bool found = false;

    line();
    cout << "         UPDATE GPA\n";
    line();

    cout << "Enter Student ID: ";
    while (!(cin >> id)) {
        cout << "Invalid input! Enter numeric ID: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    // Loop to search for the specific student ID within the records
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {

            // Pointer used to directly modify GPA value in memory
            float *ptr = &students[i].gpa;

            cout << "Student Name: " << students[i].name << endl;
            cout << "Current GPA : " << *ptr << endl;

            cout << "Enter New GPA (0 - 4): ";
            while (!(cin >> *ptr) || *ptr < 0 || *ptr > 4) {
                cout << "Invalid GPA! Enter between 0 and 4: ";
                cin.clear();
                cin.ignore(1000, '\n');
            }

            cout << "\nGPA updated successfully!\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student not found!\n";
    }
}

// =============================
// GPA STATISTICS
// =============================
void statistics(Student students[], int count) {
    if (count == 0) {
        cout << "No data available.\n";
        return;
    }

    float sum = 0;
    float highest = students[0].gpa;
    float lowest = students[0].gpa;

    // Loop to calculate sum and determine max/min GPA values
    for (int i = 0; i < count; i++) {
        sum += students[i].gpa;

        if (students[i].gpa > highest)
            highest = students[i].gpa;

        if (students[i].gpa < lowest)
            lowest = students[i].gpa;
    }

    float average = sum / count;

    line();
    cout << "         GPA STATISTICS\n";
    line();

    cout << "Total Students : " << count << endl;
    cout << "Average GPA    : " << fixed << setprecision(2) << average << endl;
    cout << "Highest GPA    : " << highest << endl;
    cout << "Lowest GPA     : " << lowest << endl;

    line();
}

// =============================
// SAVE TO FILE
// =============================
void saveFile(Student students[], int count) {
    ofstream file("students.txt");

    // Loop to write each student's record into the text file sequentially
    for (int i = 0; i < count; i++) {
        file << "Student " << (i + 1) << ":" << endl;
        file << "ID: " << students[i].id << endl;
        file << "Name: " << students[i].name << endl;
        file << "Dept: " << students[i].department << endl;
        file << "GPA: " << students[i].gpa << endl;
        file << "-----------------------" << endl;
    }

    file.close();
}

// =============================
// LOAD FROM FILE
// =============================
void loadFile(Student students[], int &count) {
    ifstream file("students.txt");

    if (!file) {
        count = 0;
        return;
    }

    count = 0;
    string temp;

    // Read the structured file format using a while loop until end of file
    while (file >> temp) {
        file >> temp; // skip "Student X:"

        file >> temp; // "ID:"
        file >> students[count].id;
        file.ignore();

        file >> temp; // "Name:"
        file.ignore();
        getline(file, students[count].name);

        file >> temp; // "Dept:"
        file.ignore();
        getline(file, students[count].department);

        file >> temp; // "GPA:"
        file >> students[count].gpa;

        file.ignore();
        string divider;
        getline(file, divider); // skip dashed line

        count++;
    }

    file.close();
}
