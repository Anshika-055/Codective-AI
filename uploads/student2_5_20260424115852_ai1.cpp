#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Student {
public:
    int roll;
    string name;
    int age;
    float marks1, marks2, marks3;

    void input() {
        cout << "Enter Roll Number: ";
        cin >> roll;

        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cout << "Enter Marks in Subject 1: ";
        cin >> marks1;

        cout << "Enter Marks in Subject 2: ";
        cin >> marks2;

        cout << "Enter Marks in Subject 3: ";
        cin >> marks3;
    }

    void display() {
        cout << "\nRoll Number: " << roll;
        cout << "\nName: " << name;
        cout << "\nAge: " << age;
        cout << "\nMarks1: " << marks1;
        cout << "\nMarks2: " << marks2;
        cout << "\nMarks3: " << marks3;
        cout << "\nAverage: " << average();
        cout << "\n----------------------";
    }

    float average() {
        return (marks1 + marks2 + marks3) / 3;
    }
};

vector<Student> students;

void addStudent() {
    Student s;
    s.input();
    students.push_back(s);
    cout << "Student added successfully!\n";
}

void displayStudents() {
    if (students.empty()) {
        cout << "No records found.\n";
        return;
    }

    for (int i = 0; i < students.size(); i++) {
        students[i].display();
    }
}

void searchStudent() {
    int roll;
    cout << "Enter Roll Number to search: ";
    cin >> roll;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].roll == roll) {
            students[i].display();
            return;
        }
    }

    cout << "Student not found.\n";
}

void updateStudent() {
    int roll;
    cout << "Enter Roll Number to update: ";
    cin >> roll;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].roll == roll) {
            cout << "Enter new details:\n";
            students[i].input();
            cout << "Updated successfully!\n";
            return;
        }
    }

    cout << "Student not found.\n";
}

void deleteStudent() {
    int roll;
    cout << "Enter Roll Number to delete: ";
    cin >> roll;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].roll == roll) {
            students.erase(students.begin() + i);
            cout << "Deleted successfully!\n";
            return;
        }
    }

    cout << "Student not found.\n";
}

void saveToFile() {
    ofstream file("students.txt");

    for (int i = 0; i < students.size(); i++) {
        file << students[i].roll << endl;
        file << students[i].name << endl;
        file << students[i].age << endl;
        file << students[i].marks1 << endl;
        file << students[i].marks2 << endl;
        file << students[i].marks3 << endl;
    }

    file.close();
    cout << "Saved to file successfully!\n";
}

void loadFromFile() {
    ifstream file("students.txt");

    Student s;

    while (file >> s.roll) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file >> s.marks1;
        file >> s.marks2;
        file >> s.marks3;

        students.push_back(s);
    }

    file.close();
    cout << "Loaded from file successfully!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== Student Management System =====";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Save to File";
        cout << "\n7. Load from File";
        cout << "\n8. Exit";
        cout << "\nEnter choice: ";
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
                saveToFile();
                break;

            case 7:
                loadFromFile();
                break;

            case 8:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    return 0;
}