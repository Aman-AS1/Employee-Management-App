#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>

using namespace std;

class Employee {
public:
    string name, id, designation, experience;
    int age{}, ctc{};

    void input() {
        cout << "\nEnter Name: ";
        cin >> name;
        cout << "Enter Employee ID: ";
        cin >> id;
        cout << "Enter Designation: ";
        cin >> designation;
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter CTC: ";
        cin >> ctc;
        cout << "Enter Experience: ";
        cin >> experience;
    }

    void display() const {
        cout << name << "\t" << id << "\t" << designation << "\t" 
             << age << "\t" << ctc << "\t" << experience << "\n";
    }
};

class EmployeeManagement {
private:
    const string filename = "Employee_Record.txt";

    void waitForEnter() {
        cout << "\nPress Enter to continue...";
        cin.ignore();
        cin.get();
    }

public:
    void menu();
    void insert();
    void display();
    void modify();
    void search();
    void removeRecord();
};

void EmployeeManagement::menu() {
    while (true) {
        system("clear||cls");
        cout << "\n==============================";
        cout << "\n EMPLOYEE MANAGEMENT SYSTEM";
        cout << "\n==============================";
        cout << "\n1. Add New Employee";
        cout << "\n2. Display All Employees";
        cout << "\n3. Modify Employee";
        cout << "\n4. Search Employee";
        cout << "\n5. Delete Employee";
        cout << "\n6. Exit";
        cout << "\n==============================";
        cout << "\nEnter your choice: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: insert(); break;
            case 2: display(); break;
            case 3: modify(); break;
            case 4: search(); break;
            case 5: removeRecord(); break;
            case 6:
                cout << "\nExiting system... Goodbye!\n";
                return;
            default:
                cout << "\nInvalid choice! Try again.";
        }
    }
}

void EmployeeManagement::insert() {
    system("clear||cls");
    Employee emp;
    emp.input();

    ofstream file(filename, ios::app);
    if (!file) {
        cerr << "Error opening file for writing!\n";
        return;
    }

    file << emp.name << " " << emp.id << " " << emp.designation << " "
         << emp.age << " " << emp.ctc << " " << emp.experience << "\n";

    file.close();
    cout << "\nEmployee record added successfully!";
    waitForEnter();
}

void EmployeeManagement::display() {
    system("clear||cls");
    ifstream file(filename);
    if (!file) {
        cerr << "\nNo data found!";
        waitForEnter();
        return;
    }

    cout << "\n-------------------------------------------------------------\n";
    cout << "NAME\tID\tDESIGNATION\tAGE\tCTC\tEXPERIENCE\n";
    cout << "-------------------------------------------------------------\n";

    Employee emp;
    while (file >> emp.name >> emp.id >> emp.designation >> emp.age >> emp.ctc >> emp.experience) {
        emp.display();
    }
    file.close();
    waitForEnter();
}

void EmployeeManagement::modify() {
    system("clear||cls");
    cout << "\nEnter Employee ID to modify: ";
    string empId;
    cin >> empId;

    ifstream file(filename);
    if (!file) {
        cerr << "\nNo data found!";
        waitForEnter();
        return;
    }

    vector<Employee> employees;
    Employee emp;
    bool found = false;

    while (file >> emp.name >> emp.id >> emp.designation >> emp.age >> emp.ctc >> emp.experience) {
        if (emp.id == empId) {
            cout << "\nEnter new details for employee ID " << empId << ":\n";
            emp.input();
            found = true;
        }
        employees.push_back(emp);
    }
    file.close();

    ofstream outfile(filename);
    for (const auto &e : employees) {
        outfile << e.name << " " << e.id << " " << e.designation << " "
                << e.age << " " << e.ctc << " " << e.experience << "\n";
    }
    outfile.close();

    if (found)
        cout << "\nEmployee record updated successfully!";
    else
        cout << "\nEmployee ID not found!";
    waitForEnter();
}

void EmployeeManagement::search() {
    system("clear||cls");
    cout << "\nEnter Employee ID to search: ";
    string empId;
    cin >> empId;

    ifstream file(filename);
    if (!file) {
        cerr << "\nNo data found!";
        waitForEnter();
        return;
    }

    Employee emp;
    bool found = false;
    while (file >> emp.name >> emp.id >> emp.designation >> emp.age >> emp.ctc >> emp.experience) {
        if (emp.id == empId) {
            cout << "\nEmployee Found:\n";
            cout << "-------------------------------------------------------------\n";
            cout << "NAME\tID\tDESIGNATION\tAGE\tCTC\tEXPERIENCE\n";
            cout << "-------------------------------------------------------------\n";
            emp.display();
            found = true;
            break;
        }
    }
    if (!found) cout << "\nEmployee not found.";
    file.close();
    waitForEnter();
}

void EmployeeManagement::removeRecord() {
    system("clear||cls");
    cout << "\nEnter Employee ID to delete: ";
    string empId;
    cin >> empId;

    ifstream file(filename);
    if (!file) {
        cerr << "\nNo data found!";
        waitForEnter();
        return;
    }

    vector<Employee> employees;
    Employee emp;
    bool found = false;

    while (file >> emp.name >> emp.id >> emp.designation >> emp.age >> emp.ctc >> emp.experience) {
        if (emp.id != empId) {
            employees.push_back(emp);
        } else {
            found = true;
        }
    }
    file.close();

    ofstream outfile(filename);
    for (const auto &e : employees) {
        outfile << e.name << " " << e.id << " " << e.designation << " "
                << e.age << " " << e.ctc << " " << e.experience << "\n";
    }
    outfile.close();

    if (found)
        cout << "\nEmployee record deleted successfully!";
    else
        cout << "\nEmployee ID not found!";
    waitForEnter();
}

int main() {
    EmployeeManagement system;
    system.menu();
    return 0;
}
