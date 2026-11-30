#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>

using namespace std;

const int MAX_STUDENTS = 100;
const int SUBJECTS = 3;

// Enumeration: a named set of possible grade categories
enum Grade { A_GRADE, B_GRADE, C_GRADE, D_GRADE, F_GRADE };

// Structure: groups student data into one record
struct Student {
    int id;
    string name;
    string department;
    double marks[SUBJECTS];
};

Student students[MAX_STUDENTS]; // Array of structures
int studentCount = 0;
const string subjectNames[SUBJECTS] = {"Programming", "Math", "English"};

// Forward declarations
int readInt(const string &prompt, int minValue, int maxValue);
double readMarks(const string &prompt);
void showMenu();
void addStudent();
void displayStudents();
void searchStudent();
void updateMarks();
void deleteStudent();
void showAnalytics();
void showRankings();
void saveToFile();
void loadFromFile();
int findStudentIndex(int id);
double averageOf(const Student &s);
Grade gradeFromAverage(double average);
string gradeName(Grade grade);
double recursiveTotal(const double marks[], int count); // Recursion demonstration
void printStudent(const Student *student);             // Pointer demonstration

// Input helpers: string-based input prevents leftover input problems.
int readInt(const string &prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        try {
            size_t used = 0;
            int value = stoi(line, &used);
            if (used != line.size()) throw invalid_argument("extra characters");
            if (value >= minValue && value <= maxValue) return value;
            cout << "Please enter a value from " << minValue << " to " << maxValue << ".\n";
        } catch (const exception &) {
            cout << "Invalid input. Please enter a whole number.\n";
        }
    }
}

double readMarks(const string &prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        try {
            size_t used = 0;
            double value = stod(line, &used);
            if (used != line.size()) throw invalid_argument("extra characters");
            if (value >= 0 && value <= 100) return value; // Relational operators
            cout << "Marks must be between 0 and 100.\n";
        } catch (const exception &) {
            cout << "Invalid number. Enter marks from 0 to 100.\n";
        }
    }
}


void showMenu() {
    cout << "\n==================================================\n";
    cout << "       STUDENT PERFORMANCE ANALYTICS SYSTEM\n";
    cout << "==================================================\n";
    cout << " 1. Add student record\n";
    cout << " 2. Display all students\n";
    cout << " 3. Search student by ID\n";
    cout << " 4. Update student marks\n";
    cout << " 5. Delete student record\n";
    cout << " 6. Class analytics (average / highest / lowest)\n";
    cout << " 7. Student ranking\n";
    cout << " 8. Save records to file\n";
    cout << " 9. Load records from file\n";
