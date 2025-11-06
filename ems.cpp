#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>
using namespace std;

class Employee {
private:
    int id;
    string name;
    int age;
    float salary;

public:
    Employee(int id, string name, int age, float salary)
        : id(id), name(name), age(age), salary(salary) {}

    int getID() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    float getSalary() const { return salary; }

    void update(string newName, int newAge, float newSalary) {
        name = newName;
        age = newAge;
        salary = newSalary;
    }

    void display() const {
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << fixed << setprecision(2) << "Salary: " << salary << endl;
        cout << "--------------------------" << endl;
    }
};

class EmployeeManagementSystem {
private:
    vector<Employee> employees;
    int nextID = 1001;

    int getValidatedInt(const string& prompt, int minVal = 1, int maxVal = 1000) {
        int value;
        while (true) {
            cout << prompt;
            cin >> value;
            if (cin.fail() || value < minVal || value > maxVal) {
                cout << "Invalid input. Please enter a number between " << minVal << " and " << maxVal << ".\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

    float getValidatedFloat(const string& prompt, float minVal = 0.0f) {
        float value;
        while (true) {
            cout << prompt;
            cin >> value;
            if (cin.fail() || value < minVal) {
                cout << "Invalid input. Please enter a positive number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

    string getValidatedString(const string& prompt) {
        string input;
        while (true) {
            cout << prompt;
            getline(cin, input);
            if (input.empty()) {
                cout << "Input cannot be empty. Please try again.\n";
            } else {
                return input;
            }
        }
    }

public:
    void addEmployee() {
        string name = getValidatedString("Enter Name: ");
        int age = getValidatedInt("Enter Age: ", 18, 70);
        float salary = getValidatedFloat("Enter Salary: ", 0);

        employees.emplace_back(nextID++, name, age, salary);
        cout << "Employee added successfully!\n";
    }

    void displayAll() const {
        if (employees.empty()) {
            cout << "No employee records to display.\n";
            return;
        }
        cout << "\n--- Employee Records ---\n";
        for (const auto& emp : employees) {
            emp.display();
        }
    }

    void searchByID() const {
        int id = getValidatedInt("Enter ID to search: ", 1001);
        auto it = find_if(employees.begin(), employees.end(),
                          [id](const Employee& e) { return e.getID() == id; });
        if (it != employees.end()) {
            cout << "Employee Found:\n";
            it->display();
        } else {
            cout << "Employee with ID " << id << " not found.\n";
        }
    }

    void deleteByID() {
        int id = getValidatedInt("Enter ID to delete: ", 1001);
        auto it = remove_if(employees.begin(), employees.end(),
                            [id](const Employee& e) { return e.getID() == id; });
        if (it != employees.end()) {
            employees.erase(it, employees.end());
            cout << "Employee deleted successfully.\n";
        } else {
            cout << "Employee with ID " << id << " not found.\n";
        }
    }

    void updateEmployee() {
        int id = getValidatedInt("Enter ID to update: ", 1001);
        for (auto& emp : employees) {
            if (emp.getID() == id) {
                string name = getValidatedString("Enter new Name: ");
                int age = getValidatedInt("Enter new Age: ", 18, 70);
                float salary = getValidatedFloat("Enter new Salary: ", 0);
                emp.update(name, age, salary);
                cout << "Employee details updated successfully.\n";
                return;
            }
        }
        cout << "Employee with ID " << id << " not found.\n";
    }

    void run() {
        int choice;
        char cont;
        cout << "***** Welcome to Employee Information System *****\n";
        do {
            cout << "\n===== Menu =====\n";
            cout << "1. Add Employee\n2. Display All\n3. Search by ID\n4. Delete by ID\n5. Update Employee\n6. Exit\nEnter your choice: ";
            cin >> choice;
            if (cin.fail() || choice < 1 || choice > 6) {
                cout << "Invalid choice. Try again.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            switch (choice) {
                case 1: addEmployee(); break;
                case 2: displayAll(); break;
                case 3: searchByID(); break;
                case 4: deleteByID(); break;
                case 5: updateEmployee(); break;
                case 6: cout << "Exiting system...\n"; return;
            }
            cout << "\nDo you want to continue? (Y/N): ";
            cin >> cont;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } while (cont == 'Y' || cont == 'y');
        cout << "Thank you for using the system.\n";
    }
};

int main() {
    EmployeeManagementSystem system;
    system.run();
    return 0;
}
