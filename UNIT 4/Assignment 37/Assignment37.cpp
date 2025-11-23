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
