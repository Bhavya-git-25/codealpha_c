#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n;
    float grade[20], credit[20];
    float totalCredits = 0, totalPoints = 0, oldCgpa, oldCredits;

    cout << "Number of courses (max 20): ";
    cin >> n;
    if (n < 1 || n > 20) {
        cout << "Invalid number of courses";
        return 1;
    }

    for (int i = 0; i < n; i++) {
        cout << "Course " << i + 1 << " grade point (0-10) and credit hours: ";
        cin >> grade[i] >> credit[i];
        totalCredits += credit[i];
        totalPoints += grade[i] * credit[i];
    }

    cout << "Previous CGPA and credits (enter 0 0 if none): ";
    cin >> oldCgpa >> oldCredits;

    cout << "\nCourse\tGrade\tCredits\n";
    for (int i = 0; i < n; i++)
        cout << i + 1 << "\t" << grade[i] << "\t" << credit[i] << "\n";

    float gpa = totalPoints / totalCredits;
    float cgpa = (totalPoints + oldCgpa * oldCredits) / (totalCredits + oldCredits);

    cout << "Total credits: " << totalCredits << "\n";
    cout << "Total grade points: " << totalPoints << "\n";
    cout << fixed << setprecision(2);
    cout << "Semester GPA: " << gpa << "\n";
    cout << "CGPA: " << cgpa << "\n";
    return 0;
}