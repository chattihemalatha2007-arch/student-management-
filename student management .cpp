#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

class Student {
public:
    int rollNo;
    char name[50];
    float marks;

    void input() {
        cout << "\nEnter Roll Number: ";
        while (!(cin >> rollNo)) {
            cout << "Invalid input. Enter Roll Number: ";
            clearInput();
        }
        clearInput();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Marks: ";
        while (!(cin >> marks)) {
            cout << "Invalid input. Enter Marks: ";
            clearInput();
        }
    }

    void display() {
        cout << "\n-----------------------------";
        cout << "\nRoll Number : " << rollNo;
        cout << "\nName        : " << name;
        cout << "\nMarks       : " << marks;
        cout << "\n-----------------------------";
    }
};

void addStudent() {
    Student s;
    ofstream file("students.dat", ios::binary | ios::app);

    s.input();
    file.write((char*)&s, sizeof(s));

    file.close();
    cout << "\nStudent Added Successfully!\n";
}

void displayStudents() {
    Student s;
    ifstream file("students.dat", ios::binary);

    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    while (file.read((char*)&s, sizeof(s))) {
        s.display();
    }

    file.close();
}

void searchStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    ifstream file("students.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            s.display();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nStudent Not Found!\n";
}

void updateStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Update: ";
    while (!(cin >> roll)) {
        cout << "Invalid input. Enter Roll Number to Update: ";
        clearInput();
    }

    fstream file("students.dat", ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            cout << "\nEnter New Details:\n";
            clearInput();
            s.input();

            file.seekp(-static_cast<long long>(sizeof(s)), ios::cur);
            file.write((char*)&s, sizeof(s));

            found = true;
            cout << "\nRecord Updated Successfully!\n";
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nStudent Not Found!\n";
}

void deleteStudent() {
    Student s;
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    while (!(cin >> roll)) {
        cout << "Invalid input. Enter Roll Number to Delete: ";
        clearInput();
    }

    ifstream file("students.dat", ios::binary);
    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    ofstream temp("temp.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            found = true;
        } else {
            temp.write((char*)&s, sizeof(s));
        }
    }

    file.close();
    temp.close();

    if (found) {
        remove("students.dat");
        rename("temp.dat", "students.dat");
        cout << "\nRecord Deleted Successfully!\n";
    } else {
        remove("temp.dat");
        cout << "\nStudent Not Found!\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========";
        cout << "\n1. Add Student";
        cout << "\n2. Display All Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";
        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                cout << "\nThank You!\n";
                break;
            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}