# Assignment 37

## Write a program to illustrate operations on a BST holding numeric keys. The menu must include: • Insert • Delete • Find • Show

## Theory

A Binary Search Tree (BST) is a binary tree data structure where each node has at most two children, and for each node, all elements in its left subtree are less than the node, and all elements in its right subtree are greater than the node. This property allows for efficient insertion, deletion, and search operations.

This program implements basic BST operations:
- **Insert**: Adds a new key to the BST while maintaining the BST property.
- **Delete**: Removes a key from the BST, handling cases for leaf nodes, nodes with one child, and nodes with two children.
- **Find**: Searches for a key in the BST.
- **Show**: Displays the BST using inorder traversal, which visits nodes in sorted order.

These operations demonstrate the fundamental functionality of BSTs, which are essential for efficient data storage and retrieval in computer science.

## Code

```cpp
#include <iostream>
using namespace std;

// Structure for a tree node
struct Node_sdm {
    int key_sdm;
    Node_sdm* left_sdm;
    Node_sdm* right_sdm;
};

// Function to create a new node
Node_sdm* createNode_sdm(int key_sdm) {
    Node_sdm* newNode_sdm = new Node_sdm();
    newNode_sdm->key_sdm = key_sdm;
    newNode_sdm->left_sdm = newNode_sdm->right_sdm = nullptr;
    return newNode_sdm;
}

// Function to insert a key into the BST
Node_sdm* insert_sdm(Node_sdm* root_sdm, int key_sdm) {
    if (root_sdm == nullptr)
        return createNode_sdm(key_sdm);

    if (key_sdm < root_sdm->key_sdm)
        root_sdm->left_sdm = insert_sdm(root_sdm->left_sdm, key_sdm);
    else if (key_sdm > root_sdm->key_sdm)
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm, key_sdm);
    else
        cout << "Duplicate key not allowed!\n";

    return root_sdm;
}

// Function to find the minimum value node
Node_sdm* findMin_sdm(Node_sdm* root_sdm) {
    while (root_sdm && root_sdm->left_sdm != nullptr)
        root_sdm = root_sdm->left_sdm;
    return root_sdm;
}

// Function to delete a key from the BST
Node_sdm* deleteNode_sdm(Node_sdm* root_sdm, int key_sdm) {
    if (root_sdm == nullptr) {
        cout << "Key not found!\n";
        return root_sdm;
    }

    if (key_sdm < root_sdm->key_sdm)
        root_sdm->left_sdm = deleteNode_sdm(root_sdm->left_sdm, key_sdm);
    else if (key_sdm > root_sdm->key_sdm)
        root_sdm->right_sdm = deleteNode_sdm(root_sdm->right_sdm, key_sdm);
    else {
        // Node found
        if (root_sdm->left_sdm == nullptr && root_sdm->right_sdm == nullptr) {
            delete root_sdm;
            root_sdm = nullptr;
        }
        else if (root_sdm->left_sdm == nullptr) {
            Node_sdm* temp_sdm = root_sdm;
            root_sdm = root_sdm->right_sdm;
            delete temp_sdm;
        }
        else if (root_sdm->right_sdm == nullptr) {
            Node_sdm* temp_sdm = root_sdm;
            root_sdm = root_sdm->left_sdm;
            delete temp_sdm;
        }
        else {
            Node_sdm* temp_sdm = findMin_sdm(root_sdm->right_sdm);
            root_sdm->key_sdm = temp_sdm->key_sdm;
            root_sdm->right_sdm = deleteNode_sdm(root_sdm->right_sdm, temp_sdm->key_sdm);
        }
        cout << "Key deleted successfully.\n";
    }
    return root_sdm;
}

// Function to search for a key in BST
bool find_sdm(Node_sdm* root_sdm, int key_sdm) {
    if (root_sdm == nullptr)
        return false;
    if (root_sdm->key_sdm == key_sdm)
        return true;
    else if (key_sdm < root_sdm->key_sdm)
        return find_sdm(root_sdm->left_sdm, key_sdm);
    else
        return find_sdm(root_sdm->right_sdm, key_sdm);
}

// Function to display the BST (Inorder Traversal)
void show_sdm(Node_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return;
    show_sdm(root_sdm->left_sdm);
    cout << root_sdm->key_sdm << " ";
    show_sdm(root_sdm->right_sdm);
}

// Main function
int main() {
    Node_sdm* root_sdm = nullptr;
    int choice_sdm, key_sdm;

    do {
        cout << "\n--- Binary Search Tree Operations ---\n";
        cout << "1. Insert\n";
        cout << "2. Delete\n";
        cout << "3. Find\n";
        cout << "4. Show (Inorder Traversal)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                cout << "Enter key to insert: ";
                cin >> key_sdm;
                root_sdm = insert_sdm(root_sdm, key_sdm);
                break;
            case 2:
                cout << "Enter key to delete: ";
                cin >> key_sdm;
                root_sdm = deleteNode_sdm(root_sdm, key_sdm);
                break;
            case 3:
                cout << "Enter key to find: ";
                cin >> key_sdm;
                if (find_sdm(root_sdm, key_sdm))
                    cout << "Key found in BST.\n";
                else
                    cout << "Key not found.\n";
                break;
            case 4:
                cout << "BST (Inorder): ";
                show_sdm(root_sdm);
                cout << endl;
                break;
            case 5:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice_sdm != 5);

    return 0;
}
```

## Output
![alt text](image.png)
Sample output from running the program:

```
--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 1
Enter key to insert: 50

--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 1
Enter key to insert: 30

--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 1
Enter key to insert: 70

--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 1
Enter key to insert: 20

--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 1
Enter key to insert: 40

--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 4
BST (Inorder): 20 30 40 50 70

--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 3
Enter key to find: 40
Key found in BST.

--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 2
Enter key to delete: 30
Key deleted successfully.

--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 4
BST (Inorder): 20 40 50 70

--- Binary Search Tree Operations ---
1. Insert
2. Delete
3. Find
4. Show (Inorder Traversal)
5. Exit
Enter your choice: 5
Exiting program.
```

## Conclusion

This program successfully demonstrates the core operations of a Binary Search Tree, including insertion, deletion, search, and display. The BST maintains its properties through these operations, ensuring that elements are stored in a way that allows for efficient searching and sorting. These fundamental operations are crucial for understanding tree-based data structures and their applications in computer science, such as in databases, file systems, and search algorithms.
