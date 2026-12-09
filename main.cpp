#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct StudentInfo {
    int rollNo;
    string name;
    string studentClass;
};

class Student {
public:
    StudentInfo info;
    int marks[5];
    int total;
    float percentage;
    char grade;

    void input() {
        cout << "\nEnter Student Name: ";
        getline(cin >> ws, info.name);

        cout << "Enter Class: ";
        cin >> info.studentClass;

        cout << "\nEnter Marks of 5 Subjects:\n";
        total = 0;

        for (int i = 0; i < 5; i++) {
            do {
                cout << "Subject " << i + 1 << ": ";
                cin >> marks[i];

                if (marks[i] < 0 || marks[i] > 100)
                    cout << "Enter marks between 0 and 100!\n";

            } while (marks[i] < 0 || marks[i] > 100);

            total += marks[i];
        }

        calculate(total);
    }

    void calculate(int totalMarks) {
        total = totalMarks;
        percentage = total / 5.0;
        calculate(percentage);
    }

    void calculate(float percent) {
        percentage = percent;

        if (percentage >= 90)
            grade = 'A';
        else if (percentage >= 75)
            grade = 'B';
        else if (percentage >= 60)
            grade = 'C';
        else if (percentage >= 40)
            grade = 'D';
        else
            grade = 'F';
    }

    void display() {
        cout << "\n========== REPORT CARD ==========\n";
        cout << "Name: " << info.name << endl;
        cout << "Roll Number: " << info.rollNo << endl;
        cout << "Class: " << info.studentClass << endl;

        cout << "\nSubject Marks:\n";

        for (int i = 0; i < 5; i++)
            cout << "Subject " << i + 1 << ": "
                 << marks[i] << endl;

        cout << "\nTotal: " << total << "/500";
        cout << "\nPercentage: " << fixed << setprecision(2)
             << percentage << "%";
        cout << "\nGrade: " << grade;

        if (grade == 'F')
            cout << "\nResult: FAIL";
        else
            cout << "\nResult: PASS";

        cout << "\n=================================\n";
    }
};

int main() {
    int n, choice, count = 0;

    cout << "SCHOOL REPORT CARD GENERATOR\n";
    cout << "Enter Maximum Number of Students: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid Number of Students!";
        return 0;
    }

    Student* students = new Student[n];

    do {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Display Class Topper\n";
        cout << "7. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            if (count < n) {
                int roll, duplicate = 0;

                cout << "Enter Roll Number: ";
                cin >> roll;

                for (int i = 0; i < count; i++) {
                    if (students[i].info.rollNo == roll)
                        duplicate = 1;
                }

                if (duplicate) {
                    cout << "Roll Number Already Exists!\n";
                }
                else {
                    students[count].info.rollNo = roll;
                    students[count].input();
                    count++;
                    cout << "Student Added Successfully!\n";
                }
            }
            else {
                cout << "Student Limit Reached!\n";
            }
            break;
        }

        case 2:
            if (count == 0)
                cout << "No Student Records Found!\n";

            for (int i = 0; i < count; i++)
                students[i].display();
            break;

        case 3: {
            int roll, found = 0;

            cout << "Enter Roll Number: ";
            cin >> roll;

            for (int i = 0; i < count; i++) {
                if (students[i].info.rollNo == roll) {
                    students[i].display();
                    found = 1;
                    break;
                }
            }

            if (!found)
                cout << "Student Not Found!\n";

            break;
        }

        case 4: {
            int roll, found = 0;

            cout << "Enter Roll Number to Update: ";
            cin >> roll;

            for (int i = 0; i < count; i++) {
                if (students[i].info.rollNo == roll) {
                    cout << "Enter Updated Details:\n";
                    students[i].input();
                    cout << "Record Updated Successfully!\n";
                    found = 1;
                    break;
                }
            }

            if (!found)
                cout << "Student Not Found!\n";

            break;
        }

        case 5: {
            int roll, found = 0;

            cout << "Enter Roll Number to Delete: ";
            cin >> roll;

            for (int i = 0; i < count; i++) {
                if (students[i].info.rollNo == roll) {
                    for (int j = i; j < count - 1; j++)
                        students[j] = students[j + 1];

                    count--;
                    found = 1;

                    cout << "Student Deleted Successfully!\n";
                    break;
                }
            }

            if (!found)
                cout << "Student Not Found!\n";

            break;
        }

        case 6: {
            if (count == 0) {
                cout << "No Student Records Found!\n";
            }
            else {
                int topper = 0;

                for (int i = 1; i < count; i++) {
                    if (students[i].total > students[topper].total)
                        topper = i;
                }

                cout << "\n========== CLASS TOPPER ==========\n";
                students[topper].display();
            }

            break;
        }

        case 7:
            cout << "Thank You! Program Closed.\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 7);

    delete[] students;

    return 0;
}
