=====================================================================================
   LANGUAGE       : C++
=====================================================================================*/
/*========================================================
                LIBRARY BOOK TRACKING SYSTEM
==========================================================

PURPOSE:
This program manages library books. It stores book details
using a structure, reads books from a file into an array,
allows borrowing and returning using pointers, searches books
using array traversal, displays available books, and saves the
updated data back to the file.

----------------------------------------------------------
PSEUDOCODE:
----------------------------------------------------------

START

Create an array of Book structures
Set count to 0

Load book data from file

Display welcome message

Repeat until user chooses to exit:

    Display menu
    Ask user to enter a choice

    If input is invalid:
        clear input and ask again

    If choice is 1:
        Add a new book
        Check that book ID is unique
        Set status as Available

    If choice is 2:
        Display all books

    If choice is 3:
        Search for a book by ID

    If choice is 4:
        Borrow a book
        Search using array traversal
        Use pointer to change status to Borrowed

    If choice is 5:
        Return a book
        Search using array traversal
        Use pointer to change status to Available

    If choice is 6:
        Display only available books

    If choice is 7:
        Save all data to file and exit

    If choice is invalid:
        Show error message

END REPEAT

END

==========================================================
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

/*
==========================================================
                LIBRARY BOOK TRACKING SYSTEM
==========================================================

This program:
- Stores book info using struct
- Uses array to store many books
- Reads and writes from file
- Uses pointer to update status
- Allows searching and displaying available books
==========================================================
*/

// =============================
struct Book {
    int id;
    string title;
    string author;
    string status;
};

// =============================
void welcome();
void menu();
void line();
void pause();

void addBook(Book books[], int &count);
void displayBooks(Book books[], int count);
void searchBook(Book books[], int count);
void borrowBook(Book books[], int count);
void returnBook(Book books[], int count);
void displayAvailable(Book books[], int count);

void saveFile(Book books[], int count);
void loadFile(Book books[], int &count);

// =============================
int main() {
    Book books[100];
    int count = 0;
    int choice;

    loadFile(books, count); // Initialize the system by loading stored records
    welcome();

    // Loop continues until the user selects choice 7 to exit
    do {
        menu();

        cout << "Enter choice: ";
        cin >> choice;

        // Input validation for menu selection to prevent crash on non-integer input
        while (cin.fail()) {
            cout << "Invalid! Enter number: ";
            cin.clear();
            cin.ignore(1000, '\n');
            cin >> choice;
        }

        // Logic switch to execute the requested library operation
        switch (choice) {
            case 1:
                addBook(books, count);
                pause();
                break;
            case 2:
                displayBooks(books, count);
                pause();
                break;
            case 3:
                searchBook(books, count);
                pause();
                break;
            case 4:
                borrowBook(books, count);
                pause();
                break;
            case 5:
                returnBook(books, count);
                pause();
                break;
            case 6:
                displayAvailable(books, count);
                pause();
                break;
            case 7:
                saveFile(books, count);
                cout << "\nSaved successfully. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice!\n";
                pause();
        }

    } while (choice != 7);

    return 0;
}

// =============================
void welcome() {
    cout << "=========================================\n";
    cout << "       WELCOME TO THE LIBRARY \n";
    cout << "=========================================\n";
    cout << "Manage books easily (Add, Search, Borrow)\n";
    cout << "=========================================\n";
}

// =============================
void menu() {
    cout << "\n----------- MENU -----------\n";
    cout << "1. Add Book\n";
    cout << "2. Display Books\n";
    cout << "3. Search Book\n";
    cout << "4. Borrow Book\n";
    cout << "5. Return Book\n";
    cout << "6. Available Books\n";
    cout << "7. Save and Exit\n";
    cout << "----------------------------\n";
}

void line() {
    cout << "----------------------------\n";
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// =============================
// ADD BOOK
// =============================
void addBook(Book books[], int &count) {
    line();
    cout << "ADD NEW BOOK\n";
    line();

    // Basic validation to ensure the ID entered is a numeric value
    cout << "Enter Book ID: ";
    while (!(cin >> books[count].id)) {
        cout << "Invalid! Enter number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cin.ignore();

    cout << "Enter Title: ";
    getline(cin, books[count].title);

    cout << "Enter Author: ";
    getline(cin, books[count].author);

    // Every new book starts with the "Available" status by default
    books[count].status = "Available";

    count++;
    cout << "Book added successfully!\n";
}

// =============================
// DISPLAY ALL
// =============================
void displayBooks(Book books[], int count) {
    if (count == 0) {
        cout << "No books.\n";
        return;
    }

    line();
    cout << "BOOK LIST\n";
    line();

    // Iterates through the book array to display details for every record
    for (int i = 0; i < count; i++) {
        cout << "ID: " << books[i].id << endl;
        cout << "Title: " << books[i].title << endl;
        cout << "Author: " << books[i].author << endl;
        cout << "Status: " << books[i].status << endl;
        line();
    }
}

// =============================
// SEARCH
// =============================
void searchBook(Book books[], int count) {
    int id;
    bool found = false;

    cout << "Enter Book ID: ";
    cin >> id;

    // Linear search loop to find a book matching the provided ID
    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {
            cout << "\nFound Book:\n";
            cout << "Title: " << books[i].title << endl;
            cout << "Author: " << books[i].author << endl;
            cout << "Status: " << books[i].status << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Book not found!\n";
    }
}

// =============================
// BORROW (POINTER)
// =============================
void borrowBook(Book books[], int count) {
    int id;

    cout << "Enter Book ID: ";
    cin >> id;

    // Search loop to locate the book for status update
    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {

            // Pointer stores the memory address of the book's status string
            string *ptr = &books[i].status;

            // Logic to check availability before changing status
            if (*ptr == "Borrowed") {
                cout << "Already borrowed!\n";
            } else {
                *ptr = "Borrowed"; // Indirectly update the array element via pointer
                cout << "Book borrowed!\n";
            }

            return;
        }
    }

    cout << "Book not found!\n";
}

// =============================
// RETURN (POINTER)
// =============================
void returnBook(Book books[], int count) {
    int id;

    cout << "Enter Book ID: ";
    cin >> id;

    // Traverse the array to find the book being returned
    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {

            // Use pointer to point directly to the status variable in memory
            string *ptr = &books[i].status;

            // Logic to verify status before marking as available
            if (*ptr == "Available") {
                cout << "Already available!\n";
            } else {
                *ptr = "Available"; // Update the actual data using the pointer
                cout << "Book returned!\n";
            }

            return;
        }
    }

    cout << "Book not found!\n";
}

// =============================
// AVAILABLE BOOKS
// =============================
void displayAvailable(Book books[], int count) {
    bool found = false;

    line();
    cout << "AVAILABLE BOOKS\n";
    line();

    // Loop checks each book's status and only prints if it is "Available"
    for (int i = 0; i < count; i++) {
        if (books[i].status == "Available") {
            cout << books[i].title << " by " << books[i].author << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No available books.\n";
    }
}

// =============================
// SAVE FILE (CLEAR FORMAT)
// =============================
void saveFile(Book books[], int count) {
    ofstream file("books.txt");

    // Loop writes every detail of the book array into the text file
    for (int i = 0; i < count; i++) {
        file << "Book " << i + 1 << endl;
        file << "ID: " << books[i].id << endl;
        file << "Title: " << books[i].title << endl;
        file << "Author: " << books[i].author << endl;
        file << "Status: " << books[i].status << endl;
        file << "------------------" << endl;
    }

    file.close();
}

// =============================
// LOAD FILE (SIMPLE)
// =============================
void loadFile(Book books[], int &count) {
    ifstream file("books.txt");

    if (!file) {
        count = 0;
        return;
    }

    count = 0;
    string temp;

    // Parser loop to read the formatted text file and reconstruct the Book array
    while (file >> temp) {
        file >> temp; // Skips the record count label

        file >> temp;
        file >> books[count].id;

        file >> temp;
        file.ignore();
        getline(file, books[count].title);

        file >> temp;
        file.ignore();
        getline(file, books[count].author);

        file >> temp;
        file >> books[count].status;

        file.ignore(); // Clears the stream to handle the visual divider lines
        getline(file, temp);

        count++;
    }

    file.close();
}
