#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Structure to hold course information
struct Course {
    string name;
    double gradePoints;
    double creditHours;
};

int main() {
    int numCourses;
    double totalGradePoints = 0.0;
    double totalCreditHours = 0.0;
    vector<Course> courses;

    cout << "-----------------------------------" << endl;
    cout << "    Student CGPA Calculator        " << endl;
    cout << "-----------------------------------" << endl;

    // 1. Take input for the number of courses
    cout << "Enter the number of courses: ";
    while (!(cin >> numCourses) || numCourses <= 0) {
        cout << "Please enter a valid number of courses (greater than 0): ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    // 2. Input grade and credit hours for each course
    for (int i = 0; i < numCourses; i++) {
        Course c;
        cout << "\n--- Course " << (i + 1) << " ---" << endl;
        
        cout << "Course Name/ID: ";
        cin.ignore(); // Clear buffer
        getline(cin, c.name);

        cout << "Grade Points (e.g., 4.0 for A, 3.0 for B): ";
        cin >> c.gradePoints;

        cout << "Credit Hours: ";
        cin >> c.creditHours;

        courses.push_back(c);

        // 3. Calculate running totals
        totalGradePoints += (c.gradePoints * c.creditHours);
        totalCreditHours += c.creditHours;
    }

    // 4. Compute GPA/CGPA
    double cgpa = (totalCreditHours > 0) ? (totalGradePoints / totalCreditHours) : 0.0;

    // 5. Display individual course grades and final CGPA
    cout << "\n=======================================" << endl;
    cout << left << setw(15) << "Course" << setw(10) << "Grade" << setw(10) << "Credits" << endl;
    cout << "---------------------------------------" << endl;

    for (const auto& c : courses) {
        cout << left << setw(15) << c.name 
             << setw(10) << fixed << setprecision(2) << c.gradePoints 
             << setw(10) << c.creditHours << endl;
    }

    cout << "---------------------------------------" << endl;
    cout << "Total Credits: " << totalCreditHours << endl;
    cout << "Overall CGPA:  " << fixed << setprecision(2) << cgpa << endl;
    cout << "=======================================" << endl;

    return 0;
}