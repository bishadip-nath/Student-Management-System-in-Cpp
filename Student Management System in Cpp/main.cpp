#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Student
{
public:
    int roll;
    string name;
    int age;
    string course;

    void addStudent();
    void viewStudents();
    void searchStudent();
    void deleteStudent();
};

void Student::addStudent()
{
    ofstream file("students.txt", ios::app);

    cout << "\nEnter Roll Number: ";
    cin >> roll;

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, name);

    cout << "Enter Age: ";
    cin >> age;

    cin.ignore();

    cout << "Enter Course: ";
    getline(cin, course);

    file << roll << "|"
         << name << "|"
         << age << "|"
         << course << endl;

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void Student::viewStudents()
{
    ifstream file("students.txt");

    string line;

    cout << "\n===== Student Records =====\n\n";

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

void Student::searchStudent()
{
    ifstream file("students.txt");

    int searchRoll;
    bool found = false;
    string line;

    cout << "\nEnter Roll Number to Search: ";
    cin >> searchRoll;

    while (getline(file, line))
    {
        int fileRoll = stoi(line.substr(0, line.find("|")));

        if (fileRoll == searchRoll)
        {
            cout << "\nStudent Found:\n";
            cout << line << endl;
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "\nStudent Not Found!\n";
    }

    file.close();
}

void Student::deleteStudent()
{
    ifstream file("students.txt");
    ofstream tempFile("temp.txt");

    int deleteRoll;
    bool found = false;
    string line;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> deleteRoll;

    while (getline(file, line))
    {
        int fileRoll = stoi(line.substr(0, line.find("|")));

        if (fileRoll != deleteRoll)
        {
            tempFile << line << endl;
        }
        else
        {
            found = true;
        }
    }

    file.close();
    tempFile.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
    {
        cout << "\nStudent Deleted Successfully!\n";
    }
    else
    {
        cout << "\nStudent Not Found!\n";
    }
}

int main()
{
    Student s;

    int choice;

    do
    {
        cout << "\n====================================";
        cout << "\n   STUDENT MANAGEMENT SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Add Student";
        cout << "\n2. View Students";
        cout << "\n3. Search Student";
        cout << "\n4. Delete Student";
        cout << "\n5. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            s.addStudent();
            break;

        case 2:
            s.viewStudents();
            break;

        case 3:
            s.searchStudent();
            break;

        case 4:
            s.deleteStudent();
            break;

        case 5:
            cout << "\nThank You! Exiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 5);

    return 0;
}