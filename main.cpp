#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    int roll;
    string name;
    string department;
};

struct Teacher {
    int id;
    string name;
    string subject;
};
bool login() {
    string user, pass;
    cout << "========== LOGIN ==========\n";
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    if (user == "admin" && pass == "1234")
        return true;
    else
        return false;
}


Student students[20];
Teacher teachers[20];
int studentCount = 0;
int teacherCount = 0;


void loadStudents() {
    ifstream file("students.txt");
    while (file >> students[studentCount].roll) {
        file.ignore();
        getline(file, students[studentCount].name);
        getline(file, students[studentCount].department);
        studentCount++;
    }
    file.close();
}

void loadTeachers() {
    ifstream file("teachers.txt");
    while (file >> teachers[teacherCount].id) {
        file.ignore();
        getline(file, teachers[teacherCount].name);
        getline(file, teachers[teacherCount].subject);
        teacherCount++;
    }
    file.close();
}


void saveStudents() {
    ofstream file("students.txt");
    for (int i = 0; i < studentCount; i++) {
        file << students[i].roll << endl;
        file << students[i].name << endl;
        file << students[i].department << endl;
    }
    file.close();
}

void saveTeachers() {
    ofstream file("teachers.txt");
    for (int i = 0; i < teacherCount; i++) {
        file << teachers[i].id << endl;
        file << teachers[i].name << endl;
        file << teachers[i].subject << endl;
    }
    file.close();
}


void studentPanel() {
    int choice;
    do {
        cout << "\n--- STUDENT PANEL ---\n";
        cout << "1. Add Student\n2. View Students\n3. Search Student\n4. Update Student\n5. Delete Student\n6. Back\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) {
            do {
                cout << "Enter Roll No (6 digits): ";
                cin >> students[studentCount].roll;
            } while (students[studentCount].roll < 100000 || students[studentCount].roll > 999999);

            cin.ignore();
            cout << "Enter Name: ";
            getline(cin, students[studentCount].name);
            cout << "Enter Department: ";
            getline(cin, students[studentCount].department);

            studentCount++;
            saveStudents();
            cout << "Student Added Successfully!\n";
        }
        if (choice == 1){
        	if (studentCount >= 20){
        		cout << "Student Limit reached!\n";
        		return;
			}
		}

        else if (choice == 2) {
            for (int i = 0; i < studentCount; i++) {
                cout << "\nRoll: " << students[i].roll
                     << "\nName: " << students[i].name
                     << "\nDepartment: " << students[i].department << endl;
            }
        }

        else if (choice == 3) {
            int r, found = 0;
            cout << "Enter Roll to Search: ";
            cin >> r;
            for (int i = 0; i < studentCount; i++) {
                if (students[i].roll == r) {
                    cout << "\nName: " << students[i].name
                         << "\nDepartment: " << students[i].department << endl;
                    found = 1;
                }
            }
            if (!found) cout << "Student Not Found!\n";
        }

        else if (choice == 4) {
            int r, found = 0;
            cout << "Enter Roll to Update: ";
            cin >> r;
            cin.ignore();
            for (int i = 0; i < studentCount; i++) {
                if (students[i].roll == r) {
                    cout << "Enter New Name: ";
                    getline(cin, students[i].name);
                    cout << "Enter New Department: ";
                    getline(cin, students[i].department);
                    found = 1;
                }
            }
            if (found) {
                saveStudents();
                cout << "Student Updated!\n";
            } else cout << "Student Not Found!\n";
        }

        else if (choice == 5) {
            int r, found = 0;
            cout << "Enter Roll to Delete: ";
            cin >> r;
            for (int i = 0; i < studentCount; i++) {
                if (students[i].roll == r) {
                    for (int j = i; j < studentCount - 1; j++)
                        students[j] = students[j + 1];
                    studentCount--;
                    found = 1;
                }
            }
            if (found) {
                saveStudents();
                cout << "Student Deleted!\n";
            } else cout << "Student Not Found!\n";
        }

    } while (choice != 6);
}


void teacherPanel() {
    int choice;
    do {
        cout << "\n--- TEACHER PANEL ---\n";
        cout << "1. Add Teacher\n2. View Teachers\n3. Search Teacher\n4. Update Teacher\n5. Delete Teacher\n6. Back\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) {
            do {
                cout << "Enter ID (5 digits): ";
                cin >> teachers[teacherCount].id;
            } while (teachers[teacherCount].id < 10000 || teachers[teacherCount].id > 99999);

            cin.ignore();
            cout << "Enter Name: ";
            getline(cin, teachers[teacherCount].name);
            cout << "Enter Subject: ";
            getline(cin, teachers[teacherCount].subject);

            teacherCount++;
            saveTeachers();
            cout << "Teacher Added Successfully!\n";
        }

        else if (choice == 2) {
            for (int i = 0; i < teacherCount; i++) {
                cout << "\nID: " << teachers[i].id
                     << "\nName: " << teachers[i].name
                     << "\nSubject: " << teachers[i].subject << endl;
            }
        }

        else if (choice == 3) {
            int id, found = 0;
            cout << "Enter ID to Search: ";
            cin >> id;
            for (int i = 0; i < teacherCount; i++) {
                if (teachers[i].id == id) {
                    cout << "\nName: " << teachers[i].name
                         << "\nSubject: " << teachers[i].subject << endl;
                    found = 1;
                }
            }
            if (!found) cout << "Teacher Not Found!\n";
        }

        else if (choice == 4) {
            int id, found = 0;
            cout << "Enter ID to Update: ";
            cin >> id;
            cin.ignore();
            for (int i = 0; i < teacherCount; i++) {
                if (teachers[i].id == id) {
                    cout << "Enter New Name: ";
                    getline(cin, teachers[i].name);
                    cout << "Enter New Subject: ";
                    getline(cin, teachers[i].subject);
                    found = 1;
                }
            }
            if (found) {
                saveTeachers();
                cout << "Teacher Updated!\n";
            } else cout << "Teacher Not Found!\n";
        }

        else if (choice == 5) {
            int id, found = 0;
            cout << "Enter ID to Delete: ";
            cin >> id;
            for (int i = 0; i < teacherCount; i++) {
                if (teachers[i].id == id) {
                    for (int j = i; j < teacherCount - 1; j++)
                        teachers[j] = teachers[j + 1];
                    teacherCount--;
                    found = 1;
                }
            }
            if (found) {
                saveTeachers();
                cout << "Teacher Deleted!\n";
            } else cout << "Teacher Not Found!\n";
        }

    } while (choice != 6);
}


int main() {
  
    bool login();
    if (!login) {
        cout << "Access Denied!";
        return true;
    }

      int attempts = 3;
bool success = false;

while (attempts > 0) {
    if (login()) {
        success = true;
        break;
    }
    attempts--;
    cout << "Wrong login! Attempts left: " << attempts << endl;
}

if (!success) {
    cout << "Too many attempts!";
    return 0;
}	
	
    loadStudents();
    loadTeachers();

    int choice;
    do {
        cout << "\n===== UNIVERSITY MANAGEMENT SYSTEM =====\n";
        cout << "1. Student Panel\n2. Teacher Panel\n3. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) studentPanel();
        else if (choice == 2) teacherPanel();

    } while (choice != 3);

    cout << "Program Exit Successfully!\n";
    return 0;
}
