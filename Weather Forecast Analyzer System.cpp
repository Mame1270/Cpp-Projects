==========================================================
        WEATHER FORECAST ANALYZER SYSTEM
==========================================================

PURPOSE:
This program manages daily temperature forecasts.
It stores last 10 records, allows adding new forecast,
removes oldest record, calculates average using pointer,
and displays highest and lowest temperatures.

==========================================================
PSEUDOCODE:
==========================================================

START

Create array of Forecast (size 10)
Set count = 0

Load data from file

Show welcome message

Repeat until user exits:

    Show menu
    Get choice

    If choice 1:
        Add new forecast
        If array is full:
            remove oldest (shift left)
        Insert new data at end

    If choice 2:
        Display all forecasts

    If choice 3:
        Calculate average using pointer

    If choice 4:
        Find highest and lowest temperature

    If choice 5:
        Save data to file and exit

    Pause after each action

END

==========================================================
*/
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// =============================
struct Forecast {
    string day;
    float temperature;
};

// =============================
void welcome();
void menu();
void line();
void pause();

void addForecast(Forecast arr[], int &count);
void displayForecast(Forecast arr[], int count);
void averageTemp(Forecast arr[], int count);
void highLow(Forecast arr[], int count);

void saveFile(Forecast arr[], int count);
void loadFile(Forecast arr[], int &count);

// =============================
int main() {
    Forecast arr[10];
    int count = 0;
    int choice;

    loadFile(arr, count); // Populate the array with existing file data
    welcome();

    // Loop to keep the interface active until the user chooses to exit
    do {
        menu();

        cout << "Enter choice: ";
        cin >> choice;

        // Input validation loop to ensure the user enters a numeric choice
        while (cin.fail()) {
            cout << "Invalid! Enter number: ";
            cin.clear();
            cin.ignore(1000, '\n');
            cin >> choice;
        }

        // Switch structure to handle different system functionalities
        switch (choice) {
            case 1:
                addForecast(arr, count);
                pause();
                break;

            case 2:
                displayForecast(arr, count);
                pause();
                break;

            case 3:
                averageTemp(arr, count);
                pause();
                break;

            case 4:
                highLow(arr, count);
                pause();
                break;

            case 5:
                saveFile(arr, count);
                cout << "\nSaved successfully. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
                pause();
        }

    } while (choice != 5);

    return 0;
}

// =============================
void welcome() {
    cout << "=========================================\n";
    cout << "      WEATHER FORECAST ANALYZER\n";
    cout << "=========================================\n";
}

// =============================
void menu() {
    cout << "\n--------------- MENU ---------------\n";
    cout << "1. Add New Forecast\n";
    cout << "2. Display Forecasts\n";
    cout << "3. Average Temperature\n";
    cout << "4. Highest & Lowest\n";
    cout << "5. Save and Exit\n";
    cout << "------------------------------------\n";
}

void line() {
    cout << "------------------------------------\n";
}

void pause() {
    cout << "\nPress Any key to continue...";
    cin.ignore();
    cin.get();
}

// =============================
// ADD FORECAST (REMOVE OLDEST)
// =============================
void addForecast(Forecast arr[], int &count) {
    line();
    cout << "ADD NEW FORECAST\n";
    line();

    // Loop to shift all elements one index to the left to remove the oldest record
    if (count == 10) {
        for (int i = 0; i < 9; i++) {
            arr[i] = arr[i + 1];
        }
        count--;
    }

    cin.ignore();

    cout << "Enter Day: ";
    getline(cin, arr[count].day);

    // Continuous validation to check if temperature input is a valid number
    cout << "Enter Temperature: ";
    while (!(cin >> arr[count].temperature)) {
        cout << "Invalid! Enter number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    count++;
    cout << "Forecast added successfully!\n";
}

// =============================
// DISPLAY
// =============================
void displayForecast(Forecast arr[], int count) {
    if (count == 0) {
        cout << "No data.\n";
        return;
    }

    line();
    cout << "FORECAST LIST\n";
    line();

    // Loop through the stored forecast records to display their details
    for (int i = 0; i < count; i++) {
        cout << "Day: " << arr[i].day << endl;
        cout << "Temperature: " << arr[i].temperature << endl;
        line();
    }
}

// =============================
// AVERAGE USING POINTER
// =============================
void averageTemp(Forecast arr[], int count) {
    if (count == 0) {
        cout << "No data.\n";
        return;
    }

    float sum = 0;
    float *ptr;

    // Loop utilizing a pointer to access and sum up temperature values
    for (int i = 0; i < count; i++) {
        ptr = &arr[i].temperature;
        sum += *ptr;
    }

    cout << "Average Temperature: " << sum / count << endl;
}

// =============================
// HIGH & LOW
// =============================
void highLow(Forecast arr[], int count) {
    if (count == 0) {
        cout << "No data.\n";
        return;
    }

    float high = arr[0].temperature;
    float low = arr[0].temperature;

    // Iterative search through the array to identify maximum and minimum temperatures
    for (int i = 0; i < count; i++) {
        if (arr[i].temperature > high)
            high = arr[i].temperature;

        if (arr[i].temperature < low)
            low = arr[i].temperature;
    }

    cout << "Highest Temperature: " << high << endl;
    cout << "Lowest Temperature : " << low << endl;
}

// =============================
// SAVE FILE
// =============================
void saveFile(Forecast arr[], int count) {
    ofstream file("weather.txt");

    // Loop to write each structured record into the file for permanent storage
    for (int i = 0; i < count; i++) {
        file << "Record " << (i + 1) << endl;
        file << "Day: " << arr[i].day << endl;
        file << "Temp: " << arr[i].temperature << endl;
        file << "-------------------" << endl;
    }

    file.close();
}

// =============================
// LOAD FILE
// =============================
void loadFile(Forecast arr[], int &count) {
    ifstream file("weather.txt");

    if (!file) {
        count = 0;
        return;
    }

    count = 0;
    string word;

    // Loop to read formatted data back into the array from the weather text file
    while (file >> word) {
        file >> word;

        file >> word;
        file.ignore();
        getline(file, arr[count].day);

        file >> word;
        file >> arr[count].temperature;

        file.ignore();
        string skip;
        getline(file, skip);

        count++;
    }

    file.close();
}
