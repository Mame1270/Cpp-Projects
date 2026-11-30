==========================================================
                ONLINE COURSE REGISTRATION SYSTEM
==========================================================

PURPOSE:
This program manages student course registrations.
Each student has ID, name, and enrolled courses.

FEATURES:
- Uses struct + array
- Uses 2D array for courses
- File read/write
- Pointer used for updating
- Shows number of students per course

----------------------------------------------------------
PSEUDOCODE:
----------------------------------------------------------

START PROGRAM

Create an array of Student structures
Create a 2D array for courses (student-course mapping)
Set total student count to zero

Load existing student data from file

Display welcome message

REPEAT until user chooses to exit

    Display menu options

    Ask user to enter a choice

    IF input is invalid THEN
        clear input and ask again
    ENDIF

    IF choice is 1 THEN
        Add new student
        Ask for student ID
        Check that ID is unique (not already used)
        Ask for student name
        For each course:
            Ask if student is enrolled (1 or 0)
        Store all data in array
    ENDIF

    IF choice is 2 THEN
        Display all students
        Show ID, name, and registered courses
    ENDIF

    IF choice is 3 THEN
        Update student courses
        Ask for student ID
        Search for student in array
        If found:
            Use pointer to access course array
            For each course:
                Ask for new value (1 or 0)
                Update using pointer
        If not found:
            Show error message
    ENDIF

    IF choice is 4 THEN
        Calculate course statistics
        Count how many students are enrolled in each course
        Display totals for each course
    ENDIF

    IF choice is 5 THEN
        Save all student data to file
        Exit program
    ENDIF

    IF choice is invalid THEN
        Show error message
    ENDIF

UNTIL user selects Exit

END PROGRAM

==========================================================
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// =============================
const int MAX_STUDENTS = 100;
const int TOTAL_COURSES = 5;

// Global array to hold course titles for display purposes
string courseNames[TOTAL_COURSES] = {
    "Programming",
    "Mathematics",
    "Emerging Technology",
    "Engineering drawing",
    "English"
};

// =============================
struct Student {
    int id;
    string name;
};

// =============================
// TRUE 2D ARRAY: Row index represents student, Column index represents course status
// =============================
int courses[MAX_STUDENTS][TOTAL_COURSES];

// =============================
void welcome();
void menu();
void line();
void pause();

void addStudent(Student st[], int &count);
void displayStudents(Student st[], int count);
void updateCourses(Student st[], int count);
void showCourseStats(Student st[], int count);

void saveFile(Student st[], int count);
void loadFile(Student st[], int &count);

// =============================
int main() {
    Student st[MAX_STUDENTS];
    int count = 0;
    int choice;

    loadFile(st, count); // Pull stored registrations from the file on startup
    welcome();

    do {
        menu();

        cout << "Enter choice: ";
        cin >> choice;

        // Validation loop to clear cin flags if a user enters non-integer data
        while (cin.fail()) {
            cout << "Invalid input! Enter number: ";
            cin.clear();
            cin.ignore(1000, '\n');
            cin >> choice;
        }

        switch (choice) {
            case 1: addStudent(st, count); pause(); break;
            case 2: displayStudents(st, count); pause(); break;
            case 3: updateCourses(st, count); pause(); break;
            case 4: showCourseStats(st, count); pause(); break;
            case 5: saveFile(st, count); cout << "Saved!\n"; break;
            default: cout << "Invalid choice!\n"; pause();
        }

    } while (choice != 5);

    return 0;
}


// =============================
void welcome() {
    cout << "============================================\n";
    cout << "    ONLINE COURSE REGISTRATION SYSTEM\n";
    cout << "============================================\n";
    cout << "Manage student course enrollments easily.\n";
}

// =============================
void menu() {
    cout << "\n----------- MENU -----------\n";
    cout << "1. Add New Student\n";
    cout << "2. Display Students\n";
    cout << "3. Update Courses\n";
    cout << "4. Course Statistics\n";
    cout << "5. Save and Exit\n";
    cout << "----------------------------\n";
}

// =============================
void line() {
    cout << "--------------------------------------------\n";
}

// =============================
void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(1000, '\n');
    cin.get();
}

// =============================
// ADD STUDENT
// =============================
void addStudent(Student st[], int &count) {

    int newID;
    bool exists;

    // Check for ID uniqueness to prevent multiple records for one student ID
    do {
        exists = false;

        cout << "Enter Student ID: ";
        while (!(cin >> newID)) {
            cout << "Invalid! Enter number: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        for (int i = 0; i < count; i++) {
            if (st[i].id == newID) {
                cout << "ID already exists!\n";
                exists = true;
                break;
            }
        }

    } while (exists);

    st[count].id = newID;

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, st[count].name);

    cout << "Select Courses (1 = Yes, 0 = No)\n";

    // Loop through the columns of the 2D array for the current student row
    for (int i = 0; i < TOTAL_COURSES; i++) {
        cout << courseNames[i] << ": ";
        while (!(cin >> courses[count][i]) ||
               (courses[count][i] != 0 && courses[count][i] != 1)) {
            cout << "Enter 1 or 0: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    count++;
    cout << "Student added!\n";
}

// =============================
// DISPLAY
// =============================
void displayStudents(Student st[], int count) {

    if (count == 0) {
        cout << "No students.\n";
        return;
    }

    line();
    cout << "STUDENT LIST\n";
    line();

    // Nested loop: Outer iterates students (rows), Inner iterates enrollments (columns)
    for (int i = 0; i < count; i++) {
        cout << "ID: " << st[i].id << endl;
        cout << "Name: " << st[i].name << endl;

        cout << "Courses: ";
        for (int j = 0; j < TOTAL_COURSES; j++) {
            if (courses[i][j] == 1) {
                cout << courseNames[j] << " ";
            }
        }

        cout << endl;
        line();
    }
}

// =============================
// UPDATE COURSES USING POINTER
// =============================
void updateCourses(Student st[], int count) {
    int id;
    cout << "Enter Student ID: ";
    cin >> id;

    // Search for the student before attempting pointer manipulation
    for (int i = 0; i < count; i++) {
        if (st[i].id == id) {

            // Pointer 'ptr' points to the first element of the student's row in the 2D array
            int *ptr = courses[i];

            cout << "Update Courses (1/0)\n";

            // Pointer arithmetic (ptr + j) is used to navigate and modify columns
            for (int j = 0; j < TOTAL_COURSES; j++) {
                cout << courseNames[j] << ": ";
                while (!(cin >> *(ptr + j)) ||
                       (*(ptr + j) != 0 && *(ptr + j) != 1)) {
                    cout << "Enter 1 or 0: ";
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
            }

            cout << "Updated!\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

// =============================
void showCourseStats(Student st[], int count) {

    int totals[TOTAL_COURSES] = {0};

    // Column-wise traversal: Summing the 1s in each column to get enrollment totals
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < TOTAL_COURSES; j++) {
            if (courses[i][j] == 1) {
                totals[j]++;
            }
        }
    }

    line();
    cout << "COURSE ENROLLMENT\n";
    line();

    for (int i = 0; i < TOTAL_COURSES; i++) {
        cout << courseNames[i] << " : " << totals[i] << " students\n";
    }
}

// =============================
void saveFile(Student st[], int count) {
    ofstream file("courses.txt");

    // Persist structural data and 2D enrollment states into a text file
    for (int i = 0; i < count; i++) {
        file << "Student " << i + 1 << endl;
        file << "ID: " << st[i].id << endl;
        file << "Name: " << st[i].name << endl;

        for (int j = 0; j < TOTAL_COURSES; j++) {
            file << courseNames[j] << ": " << courses[i][j] << endl;
        }

        file << "---------------------\n";
    }

    file.close();
}

// =============================
void loadFile(Student st[], int &count) {
    ifstream file("courses.txt");

    if (!file) {
        count = 0;
        return;
    }

    count = 0;
    string temp;

    // Pattern-based reading to skip labels and load raw data back into memory
    while (file >> temp) {
        file >> temp; // Skip the "Student X" header

        file >> temp; // Skip "ID:"
        file >> st[count].id;

        file >> temp; // Skip "Name:"
        file.ignore();
        getline(file, st[count].name);

        for (int j = 0; j < TOTAL_COURSES; j++) {
            file >> temp; // Skip course title string
            file >> courses[count][j];
        }

        file.ignore();
        getline(file, temp); // Clean up the divider line

        count++;
    }

    file.close();
}
