#include <iostream>
#include <string>
using namespace std;

struct Employee
{
        int id;
        string name;
        string department;
        float salary;
        Employee *next;
};

class EmployeeList
{
        Employee *head;

public:
        EmployeeList()
    {
                head = NULL;
           
    }

        // Function to add employee
    void addEmployee()
    {
                Employee *newEmp = new Employee;
                cout << "Enter Employee ID: ";
                cin >> newEmp->id;
                cin.ignore();
                cout << "Enter Name: ";
                getline(cin, newEmp->name);
                cout << "Enter Department: ";
                getline(cin, newEmp->department);
                cout << "Enter Salary: ";
                cin >> newEmp->salary;
                newEmp->next = NULL;

                if (head == NULL)
        {
                        head = newEmp;
                   
        }
        else
        {
                        Employee *temp = head;
                        while (temp->next != NULL)
                temp = temp->next;
                        temp->next = newEmp;
                   
        }
                cout << "Employee added successfully!\n";
           
    }

        // Display all employees
    void displayAll()
    {
                if (head == NULL)
        {
                        cout << "No employee records found.\n";
                        return;
                   
        }
                Employee *temp = head;
                cout << "\n--- Employee Details ---\n";
                while (temp != NULL)
        {
                        cout << "ID: " << temp->id << "\nName: " << temp->name
                 << "\nDepartment: " << temp->department
                 << "\nSalary: " << temp->salary << "\n----------------------\n";
                        temp = temp->next;
                   
        }
           
    }

        // Search employee
    void searchEmployee()
    {
                int id;
                cout << "Enter Employee ID to search: ";
                cin >> id;
                Employee *temp = head;
                while (temp != NULL)
        {
                        if (temp->id == id)
            {
                                cout << "\nEmployee Found!\n";
                                cout << "ID: " << temp->id << "\nName: " << temp->name
                     << "\nDepartment: " << temp->department
                     << "\nSalary: " << temp->salary << endl;
                                return;
                           
            }
                        temp = temp->next;
                   
        }
                cout << "Employee not found.\n";
           
    }

        // Update employee
    void updateEmployee()
    {
                int id;
                cout << "Enter Employee ID to update: ";
                cin >> id;
                Employee *temp = head;
                while (temp != NULL)
        {
                        if (temp->id == id)
            {
                                cin.ignore();
                                cout << "Enter new Name: ";
                                getline(cin, temp->name);
                                cout << "Enter new Department: ";
                                getline(cin, temp->department);
                                cout << "Enter new Salary: ";
                                cin >> temp->salary;
                                cout << "Record updated successfully!\n";
                                return;
                           
            }
                        temp = temp->next;
                   
        }
                cout << "Employee not found.\n";
           
    }

        // Delete employee
    void deleteEmployee()
    {
                int id;
                cout << "Enter Employee ID to delete: ";
                cin >> id;
                if (head == NULL)
        {
                        cout << "No records to delete.\n";
                        return;
                   
        }
                if (head->id == id)
        {
                        Employee *temp = head;
                        head = head->next;
                        delete temp;
                        cout << "Employee deleted successfully.\n";
                        return;
                   
        }
                Employee *current = head;
                Employee *prev = NULL;
                while (current != NULL && current->id != id)
        {
                        prev = current;
                        current = current->next;
                   
        }
                if (current == NULL)
        {
                        cout << "Employee not found.\n";
                        return;
                   
        }
                prev->next = current->next;
                delete current;
                cout << "Employee deleted successfully.\n";
           
    }
};

int main()
{
        EmployeeList empList;
        int choice;
        do
    {
                cout << "\n--- EMPLOYEE MANAGEMENT MENU ---\n";
                cout << "1. Add Employee\n2. Display All Employees\n3. Search Employee\n4. Update Employee\n5. Delete Employee\n6. Exit\n";
                cout << "Enter your choice: ";
                cin >> choice;

                switch (choice)
        {
                    case 1:
            empList.addEmployee();
            break;
                    case 2:
            empList.displayAll();
            break;
                    case 3:
            empList.searchEmployee();
            break;
                    case 4:
            empList.updateEmployee();
            break;
                    case 5:
            empList.deleteEmployee();
            break;
                    case 6:
            cout << "Exiting program...\n";
            break;
                        default : cout << "Invalid choice! Try again.\n";
                   
        }
           
    }
    while (choice != 6)
        ;

        return 0;
}