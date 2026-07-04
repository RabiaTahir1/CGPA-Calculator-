/*
 * ==============================================================
 *  CodeAlpha C++ Programming Internship
 *  Task 1: CGPA Calculator (Professional Version)
 * ==============================================================
 *
 *  Description:
 *  This program allows a user to enter an UNLIMITED number of
 *  courses. For each course, it asks for the course name, letter
 *  grade, and credit hours, then converts the grade into a grade
 *  point using the standard 4.0 scale:
 *
 *      A = 4.0   B = 3.0   C = 2.0   D = 1.0   F = 0.0
 *
 *  After every course is entered, the grade point earned for that
 *  course is shown, and the user is asked whether they want to
 *  keep adding courses (press Enter) or finish and calculate the
 *  Overall CGPA (type "done").
 *
 *  Once finished, the program displays a neatly formatted table
 *  of all courses along with the final CGPA calculation:
 *
 *      CGPA = Sum(Grade Point x Credit Hours) / Total Credit Hours
 *
 *  Concepts used: structures, vectors, functions, iomanip,
 *  string handling, input validation, and modular programming.
 * ==============================================================
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;

// --------------------------------------------------------------
// Structure to represent a single course record
// --------------------------------------------------------------
struct Course {
    string name;
    char grade;
    double creditHours;
    double gradePoint;
};

// ==============================================================
//                     FUNCTION PROTOTYPES
// ==============================================================
void printHeader();
void printSeparator(char ch = '-', int length = 62);
void clearInputError();
string readNonEmptyLine(const string &prompt);
char readValidGrade(const string &prompt);
double readPositiveCreditHours(const string &prompt);
double gradeToPoint(char grade);
bool askContinueOrDone();
Course inputCourse(int courseNumber);
void displayCourseTable(const vector<Course> &courses);
void displaySummary(const vector<Course> &courses);

// ==============================================================
//                          MAIN FUNCTION
// ==============================================================
int main() {
    vector<Course> courses;   // Stores all entered courses
    int courseNumber = 1;     // Tracks course count for display
    bool isDone = false;      // Controls the input loop

    printHeader();
    cout << "Enter your course details below.\n";
    cout << "You can add as many courses as you like!\n";

    // ----------------------------------------------------------
    // Main input loop: keeps asking for courses until user types
    // "done" when prompted.
    // ----------------------------------------------------------
    while (!isDone) {
        printSeparator();
        cout << "Course #" << courseNumber << "\n";
        printSeparator();

        Course c = inputCourse(courseNumber);
        courses.push_back(c);

        // Show the grade point earned for this specific course
        cout << fixed << setprecision(2);
        cout << "\n-> Grade Point earned for \"" << c.name << "\": "
             << c.gradePoint << "\n";

        courseNumber++;

        // Ask user whether to continue or finish
        isDone = askContinueOrDone();
    }

    // ----------------------------------------------------------
    // Display results once the user is done entering courses
    // ----------------------------------------------------------
    if (courses.empty()) {
        cout << "\nNo courses were entered. Exiting program.\n";
        return 0;
    }

    displayCourseTable(courses);
    displaySummary(courses);

    return 0;
}

// ==============================================================
//                     FUNCTION DEFINITIONS
// ==============================================================

// Prints the application's title banner
void printHeader() {
    printSeparator('=');
    cout << "|" << string(20, ' ') << "CGPA CALCULATOR" << string(25, ' ') << "|\n";
    cout << "|" << string(15, ' ') << "CodeAlpha C++ Internship" << string(21, ' ') << "|\n";
    printSeparator('=');
}

// Prints a horizontal line separator for clean formatting
void printSeparator(char ch, int length) {
    cout << string(length, ch) << "\n";
}

// Clears the input stream after an invalid entry
void clearInputError() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Reads a non-empty line of text (used for course name)
string readNonEmptyLine(const string &prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);

        // Trim leading/trailing whitespace
        size_t start = input.find_first_not_of(" \t");
        size_t end = input.find_last_not_of(" \t");

        if (start != string::npos) {
            input = input.substr(start, end - start + 1);
            return input;
        }

        cout << "Course name cannot be empty. Please try again.\n";
    }
}

// Converts a letter grade to its grade point on a 4.0 scale.
// Returns -1.0 if the grade is invalid.
double gradeToPoint(char grade) {
    grade = static_cast<char>(toupper(grade));
    switch (grade) {
        case 'A': return 4.0;
        case 'B': return 3.0;
        case 'C': return 2.0;
        case 'D': return 1.0;
        case 'F': return 0.0;
        default:  return -1.0;
    }
}

// Reads and validates a single-letter grade (A, B, C, D, or F)
char readValidGrade(const string &prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);

        // Remove any accidental whitespace
        size_t start = input.find_first_not_of(" \t");
        if (start != string::npos) {
            input = input.substr(start);
        }

        if (input.length() == 1 && gradeToPoint(input[0]) >= 0.0) {
            return static_cast<char>(toupper(input[0]));
        }

        cout << "Invalid grade! Please enter one of: A, B, C, D, F.\n";
    }
}

// Reads and validates a positive number for credit hours
double readPositiveCreditHours(const string &prompt) {
    string input;
    double value;

    while (true) {
        cout << prompt;
        getline(cin, input);

        try {
            size_t pos;
            value = stod(input, &pos);

            // Ensure the entire input was a valid number and it's positive
            if (pos == input.length() && value > 0.0) {
                return value;
            }
        } catch (...) {
            // stod throws if input isn't a valid number; fall through to error
        }

        cout << "Invalid credit hours! Please enter a positive number (e.g. 3 or 3.5).\n";
    }
}

// Asks the user whether to continue adding courses or finish.
// Returns true if the user typed "done", false otherwise (Enter pressed).
bool askContinueOrDone() {
    cout << "\nIf you want to calculate Overall CGPA, type 'done'.\n";
    cout << "Otherwise, press Enter to continue: ";

    string response;
    getline(cin, response);

    // Normalize response to lowercase for comparison
    for (char &ch : response) {
        ch = static_cast<char>(tolower(ch));
    }

    // Trim whitespace
    size_t start = response.find_first_not_of(" \t");
    if (start == string::npos) {
        return false; // User just pressed Enter -> continue
    }
    size_t end = response.find_last_not_of(" \t");
    response = response.substr(start, end - start + 1);

    return response == "done";
}

// Gathers all details for a single course from the user
Course inputCourse(int courseNumber) {
    Course c;

    c.name = readNonEmptyLine("Enter Course Name: ");
    c.grade = readValidGrade("Enter Letter Grade (A/B/C/D/F): ");
    c.creditHours = readPositiveCreditHours("Enter Credit Hours: ");
    c.gradePoint = gradeToPoint(c.grade);

    return c;
}

// Displays a neatly formatted table of all entered courses
void displayCourseTable(const vector<Course> &courses) {
    cout << "\n";
    printSeparator('=');
    cout << "|" << string(20, ' ') << "COURSE SUMMARY TABLE" << string(20, ' ') << "|\n";
    printSeparator('=');

    cout << left
         << setw(22) << "Course Name"
         << setw(8)  << "Grade"
         << setw(15) << "Credit Hours"
         << setw(12) << "Grade Point"
         << "\n";
    printSeparator();

    for (const auto &c : courses) {
        cout << left << setw(22) << c.name
             << setw(8) << c.grade
             << setw(15) << fixed << setprecision(1) << c.creditHours
             << setw(12) << fixed << setprecision(2) << c.gradePoint
             << "\n";
    }

    printSeparator('=');
}

// Calculates and displays the final CGPA summary
void displaySummary(const vector<Course> &courses) {
    double totalCreditHours = 0.0;
    double totalGradePoints = 0.0; // Sum of (grade point x credit hours)

    for (const auto &c : courses) {
        totalCreditHours += c.creditHours;
        totalGradePoints += (c.gradePoint * c.creditHours);
    }

    double cgpa = (totalCreditHours > 0.0) ? (totalGradePoints / totalCreditHours) : 0.0;

    cout << "\n";
    printSeparator('=');
    cout << "|" << string(21, ' ') << "FINAL RESULTS" << string(28, ' ') << "|\n";
    printSeparator('=');

    cout << fixed << setprecision(2);
    cout << "Total Courses      : " << courses.size() << "\n";
    cout << "Total Credit Hours : " << totalCreditHours << "\n";
    cout << "Overall CGPA       : " << cgpa << "\n";
    printSeparator('=');

    cout << "\nThank you for using the CGPA Calculator!\n";
}
