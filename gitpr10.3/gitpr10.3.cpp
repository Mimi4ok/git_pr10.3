// gitpr10.3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <cstdio>
using namespace std;

struct Student {
    string surname;
    string initials;
    int grades[5];
};

int inputInt(const string& prompt, int minValue = 2, int maxValue = 5) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (!cin.fail() && value >= minValue && value <= maxValue) {
            cin.ignore(1000, '\n');
            return value;
        }
        else {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}

Student inputStudent() {
    Student s;
    cout << "Surname: ";
    getline(cin, s.surname);
    cout << "Initials: ";
    getline(cin, s.initials);
    for (int i = 0; i < 5; ++i)
        s.grades[i] = inputInt("Grade for subject " + to_string(i + 1) + ": ");
    return s;
}

void printStudent(const Student& s) {
    cout << s.surname << " " << s.initials << " | ";
    for (int i = 0; i < 5; ++i)
        cout << s.grades[i] << " ";
    cout << "\n";
}

void printAllStudents(Student* students, int size) {
    for (int i = 0; i < size; ++i)
        printStudent(students[i]);
}

Student* addStudent(Student* students, int& size) {
    Student* newArray = new Student[size + 1];
    for (int i = 0; i < size; ++i)
        newArray[i] = students[i];
    newArray[size] = inputStudent();
    size++;
    delete[] students;
    return newArray;
}

void editStudent(Student& s) {
    cout << "Editing student " << s.surname << " " << s.initials << "\n";
    cout << "New surname (leave empty to keep): ";
    string temp;
    getline(cin, temp);
    if (!temp.empty()) s.surname = temp;

    cout << "New initials (leave empty to keep): ";
    getline(cin, temp);
    if (!temp.empty()) s.initials = temp;

    for (int i = 0; i < 5; ++i) {
        cout << "Grade for subject " << i + 1 << " (0 to keep current): ";
        int grade;
        cin >> grade;
        cin.ignore(1000, '\n');
        if (grade >= 2 && grade <= 5) s.grades[i] = grade;
    }
}

Student* deleteStudent(Student* students, int& size, int index) {
    if (index < 0 || index >= size) return students;
    Student* newArray = new Student[size - 1];
    for (int i = 0, j = 0; i < size; ++i)
        if (i != index) newArray[j++] = students[i];
    size--;
    delete[] students;
    return newArray;
}

Student* readFromFile(const string& filename, int& size) {
    FILE* f = fopen(filename.c_str(), "r");
    if (!f) {
        cout << "Failed to open file.\n";
        size = 0;
        return nullptr;
    }
    fscanf(f, "%d\n", &size);
    Student* students = new Student[size];
    char buffer[256];
    for (int i = 0; i < size; ++i) {
        fgets(buffer, 256, f);
        buffer[strlen(buffer) - 1] = '\0';
        students[i].surname = buffer;

        fgets(buffer, 256, f);
        buffer[strlen(buffer) - 1] = '\0';
        students[i].initials = buffer;

        for (int j = 0; j < 5; ++j)
            fscanf(f, "%d", &students[i].grades[j]);
        fscanf(f, "\n");
    }
    fclose(f);
    return students;
}

void writeToFile(const string& filename, Student* students, int size) {
    FILE* f = fopen(filename.c_str(), "w");
    if (!f) {
        cout << "Failed to open file for writing.\n";
        return;
    }
    fprintf(f, "%d\n", size);
    for (int i = 0; i < size; ++i) {
        fprintf(f, "%s\n", students[i].surname.c_str());
        fprintf(f, "%s\n", students[i].initials.c_str());
        for (int j = 0; j < 5; ++j)
            fprintf(f, "%d ", students[i].grades[j]);
        fprintf(f, "\n");
    }
    fclose(f);
}

bool allGradesFive(const Student& s) {
    for (int i = 0; i < 5; ++i)
        if (s.grades[i] != 5) return false;
    return true;
}

bool hasThree(const Student& s) {
    for (int i = 0; i < 5; ++i)
        if (s.grades[i] == 3) return true;
    return false;
}

bool hasSingleTwo(const Student& s) {
    int count = 0;
    for (int i = 0; i < 5; ++i)
        if (s.grades[i] == 2) count++;
    return count == 1;
}

void printStudentsByCriteria(Student* students, int size, bool (*criteria)(const Student&)) {
    for (int i = 0; i < size; ++i)
        if (criteria(students[i]))
            printStudent(students[i]);
}

void menu() {
    int size = 0;
    Student* students = nullptr;
    string filename;

    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Read data from file\n";
        cout << "2. Write data to file\n";
        cout << "3. Add student\n";
        cout << "4. Edit student\n";
        cout << "5. Delete student\n";
        cout << "6. Show all students\n";
        cout << "7. Show students with all 5s\n";
        cout << "8. Show students with threes\n";
        cout << "9. Show students with single two\n";
        cout << "0. Exit\n";

        int choice;
        cout << "Select option: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        switch (choice) {
        case 1:
            cout << "Enter filename to read: ";
            getline(cin, filename);
            delete[] students;
            students = readFromFile(filename, size);
            break;
        case 2:
            cout << "Enter filename to write: ";
            getline(cin, filename);
            writeToFile(filename, students, size);
            break;
        case 3:
            students = addStudent(students, size);
            break;
        case 4:
            if (size == 0) { cout << "Student list empty.\n"; break; }
            {
                int idx;
                cout << "Index of student to edit (0-" << size - 1 << "): ";
                cin >> idx;
                cin.ignore(1000, '\n');
                editStudent(students[idx]);
            }
            break;
        case 5:
            if (size == 0) { cout << "Student list empty.\n"; break; }
            {
                int idx;
                cout << "Index of student to delete (0-" << size - 1 << "): ";
                cin >> idx;
                cin.ignore(1000, '\n');
                students = deleteStudent(students, size, idx);
            }
            break;
        case 6:
            printAllStudents(students, size);
            break;
        case 7:
            printStudentsByCriteria(students, size, allGradesFive);
            break;
        case 8:
            printStudentsByCriteria(students, size, hasThree);
            break;
        case 9:
            printStudentsByCriteria(students, size, hasSingleTwo);
            break;
        case 0:
            delete[] students;
            return;
        }
    }
}

int main() {
    menu();
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
