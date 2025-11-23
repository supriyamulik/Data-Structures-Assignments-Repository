#include <iostream>
#include <string>
using namespace std;

// Structure to store employee details
struct Employee_sdm {
    int empid_sdm;
    string name_sdm;
    float salary_sdm;
    Employee_sdm* left_sdm;
    Employee_sdm* right_sdm;
};

// Function to create a new employee node
Employee_sdm* createNode_sdm(int id_sdm, string name_sdm, float salary_sdm) {
    Employee_sdm* newNode_sdm = new Employee_sdm();
    newNode_sdm->empid_sdm = id_sdm;
    newNode_sdm->name_sdm = name_sdm;
    newNode_sdm->salary_sdm = salary_sdm;
    newNode_sdm->left_sdm = newNode_sdm->right_sdm = nullptr;
    return newNode_sdm;
}

// Function to insert employee data into BST (sorted by empid)
Employee_sdm* insert_sdm(Employee_sdm* root_sdm, int id_sdm, string name_sdm, float salary_sdm) {
    if (root_sdm == nullptr)
        return createNode_sdm(id_sdm, name_sdm, salary_sdm);

    if (id_sdm < root_sdm->empid_sdm)
        root_sdm->left_sdm = insert_sdm(root_sdm->left_sdm, id_sdm, name_sdm, salary_sdm);
    else if (id_sdm > root_sdm->empid_sdm)
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm, id_sdm, name_sdm, salary_sdm);
    else
        cout << "Duplicate Employee ID not allowed!\n";

    return root_sdm;
}

// Function to search for an employee by ID
Employee_sdm* search_sdm(Employee_sdm* root_sdm, int id_sdm) {
    if (root_sdm == nullptr || root_sdm->empid_sdm == id_sdm)
        return root_sdm;

    if (id_sdm < root_sdm->empid_sdm)
        return search_sdm(root_sdm->left_sdm, id_sdm);
    else
        return search_sdm(root_sdm->right_sdm, id_sdm);
}

// Function to display employee data in ascending order of empid
void inorder_sdm(Employee_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return;
    inorder_sdm(root_sdm->left_sdm);
    cout << "EmpID: " << root_sdm->empid_sdm
         << " | Name: " << root_sdm->name_sdm
         << " | Salary: " << root_sdm->salary_sdm << endl;
    inorder_sdm(root_sdm->right_sdm);
}

// Main function
int main() {
    Employee_sdm* root_sdm = nullptr;
    int choice_sdm;

    do {
        cout << "\n--- Employee Record Management ---\n";
        cout << "1. Insert Employee Record\n";
        cout << "2. Search Employee by ID\n";
        cout << "3. Display All Employees (Sorted by EmpID)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        if (choice_sdm == 1) {
            int id_sdm;
            string name_sdm;
            float salary_sdm;
            cout << "Enter Employee ID: ";
            cin >> id_sdm;
            cout << "Enter Name: ";
            cin >> name_sdm;
            cout << "Enter Salary: ";
            cin >> salary_sdm;
            root_sdm = insert_sdm(root_sdm, id_sdm, name_sdm, salary_sdm);
        }
        else if (choice_sdm == 2) {
            int id_sdm;
            cout << "Enter Employee ID to search: ";
            cin >> id_sdm;
            Employee_sdm* emp_sdm = search_sdm(root_sdm, id_sdm);
            if (emp_sdm != nullptr)
                cout << "Employee Found → ID: " << emp_sdm->empid_sdm
                     << ", Name: " << emp_sdm->name_sdm
                     << ", Salary: " << emp_sdm->salary_sdm << endl;
            else
                cout << "Employee with ID " << id_sdm << " not found!\n";
        }
        else if (choice_sdm == 3) {
            cout << "\n--- Employee Records (Sorted by ID) ---\n";
            inorder_sdm(root_sdm);
        }
        else if (choice_sdm == 4) {
            cout << "Exiting program...\n";
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice_sdm != 4);

    return 0;
}
