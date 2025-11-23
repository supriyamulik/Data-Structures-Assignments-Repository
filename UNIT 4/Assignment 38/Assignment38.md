# Assignment 38

##Write a program to efficiently search a particular employee record by using Tree data structure. Also sort the data on emp­id in ascending order.

## Theory

This program uses a Binary Search Tree (BST) to manage employee records efficiently. Each node in the BST represents an employee with details like employee ID (empid), name, and salary. The BST is organized such that employee IDs are used as keys, allowing for efficient insertion, search, and sorting operations.

Key operations implemented:
- **Insert**: Adds a new employee record to the BST, maintaining the BST property (left subtree < root < right subtree).
- **Search**: Quickly finds an employee record by ID using the BST search algorithm.
- **Inorder Traversal**: Displays all employee records sorted by employee ID in ascending order, as inorder traversal of a BST visits nodes in sorted order.

The BST ensures that search operations are performed in O(log n) time on average, making it efficient for large datasets. The inorder traversal naturally sorts the data by empid without additional sorting algorithms.

## Code

```cpp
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
```

## Output
![alt text](image.png)
Sample output from running the program:

```
--- Employee Record Management ---
1. Insert Employee Record
2. Search Employee by ID
3. Display All Employees (Sorted by EmpID)
4. Exit
Enter your choice: 1
Enter Employee ID: 101
Enter Name: Alice
Enter Salary: 50000

--- Employee Record Management ---
1. Insert Employee Record
2. Search Employee by ID
3. Display All Employees (Sorted by EmpID)
4. Exit
Enter your choice: 1
Enter Employee ID: 103
Enter Name: Bob
Enter Salary: 55000

--- Employee Record Management ---
1. Insert Employee Record
2. Search Employee by ID
3. Display All Employees (Sorted by EmpID)
4. Exit
Enter your choice: 1
Enter Employee ID: 102
Enter Name: Charlie
Enter Salary: 60000

--- Employee Record Management ---
1. Insert Employee Record
2. Search Employee by ID
3. Display All Employees (Sorted by EmpID)
4. Exit
Enter your choice: 3

--- Employee Records (Sorted by ID) ---
EmpID: 101 | Name: Alice | Salary: 50000
EmpID: 102 | Name: Charlie | Salary: 60000
EmpID: 103 | Name: Bob | Salary: 55000

--- Employee Record Management ---
1. Insert Employee Record
2. Search Employee by ID
3. Display All Employees (Sorted by EmpID)
4. Exit
Enter your choice: 2
Enter Employee ID to search: 102
Employee Found → ID: 102, Name: Charlie, Salary: 60000

--- Employee Record Management ---
1. Insert Employee Record
2. Search Employee by ID
3. Display All Employees (Sorted by EmpID)
4. Exit
Enter your choice: 4
Exiting program...
```

## Conclusion

This program demonstrates the practical application of Binary Search Trees for managing employee records. By using employee ID as the key, the BST enables efficient insertion and search operations, typically in O(log n) time. The inorder traversal provides a natural way to display records sorted by ID without requiring additional sorting logic. This approach is particularly useful for database-like applications where quick lookups and sorted data retrieval are essential.
