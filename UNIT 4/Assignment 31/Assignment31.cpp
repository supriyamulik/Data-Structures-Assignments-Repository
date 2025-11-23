#include <iostream>
#include <queue>
using namespace std;

// Node_sdm structure using linked list concept
struct Node_sdm {
    int data_sdm;
    Node_sdm* left_sdm;
    Node_sdm* right_sdm;

    Node_sdm(int val_sdm) {
        data_sdm = val_sdm;
        left_sdm = right_sdm = nullptr;
    }
};

// Recursive function to insert a new node in BST
Node_sdm* insert_sdm(Node_sdm* root_sdm, int val_sdm) {
    if (root_sdm == nullptr) {
        root_sdm = new Node_sdm(val_sdm);
        return root_sdm;
    }

    if (val_sdm < root_sdm->data_sdm)
        root_sdm->left_sdm = insert_sdm(root_sdm->left_sdm, val_sdm);
    else if (val_sdm > root_sdm->data_sdm)
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm, val_sdm);
    else
        cout << "Duplicate value ignored: " << val_sdm << endl;

    return root_sdm;
}

// Function to find the minimum value node (for delete)
Node_sdm* findMin_sdm(Node_sdm* root_sdm) {
    while (root_sdm && root_sdm->left_sdm != nullptr)
        root_sdm = root_sdm->left_sdm;
    return root_sdm;
}

// Recursive function to delete a node
Node_sdm* deleteNode_sdm(Node_sdm* root_sdm, int key_sdm) {
    if (root_sdm == nullptr)
        return root_sdm;

    if (key_sdm < root_sdm->data_sdm)
        root_sdm->left_sdm = deleteNode_sdm(root_sdm->left_sdm, key_sdm);
    else if (key_sdm > root_sdm->data_sdm)
        root_sdm->right_sdm = deleteNode_sdm(root_sdm->right_sdm, key_sdm);
    else {
        // Node with one child or no child
        if (root_sdm->left_sdm == nullptr) {
            Node_sdm* temp_sdm = root_sdm->right_sdm;
            delete root_sdm;
            return temp_sdm;
        } else if (root_sdm->right_sdm == nullptr) {
            Node_sdm* temp_sdm = root_sdm->left_sdm;
            delete root_sdm;
            return temp_sdm;
        }

        // Node with two children: find inorder successor
        Node_sdm* temp_sdm = findMin_sdm(root_sdm->right_sdm);
        root_sdm->data_sdm = temp_sdm->data_sdm;
        root_sdm->right_sdm = deleteNode_sdm(root_sdm->right_sdm, temp_sdm->data_sdm);
    }
    return root_sdm;
}

// Recursive function for level order display (BFS)
void levelOrder_sdm(Node_sdm* root_sdm) {
    if (root_sdm == nullptr) {
        cout << "Tree is empty!\n";
        return;
    }

    queue<Node_sdm*> q_sdm;
    q_sdm.push(root_sdm);

    cout << "\nLevelwise Display:\n";
    while (!q_sdm.empty()) {
        int levelSize_sdm = q_sdm.size();

        while (levelSize_sdm--) {
            Node_sdm* curr_sdm = q_sdm.front();
            q_sdm.pop();
            cout << curr_sdm->data_sdm << " ";

            if (curr_sdm->left_sdm)
                q_sdm.push(curr_sdm->left_sdm);
            if (curr_sdm->right_sdm)
                q_sdm.push(curr_sdm->right_sdm);
        }
        cout << endl;
    }
}

// Recursive creation of BST (user input)
Node_sdm* createBST_sdm() {
    Node_sdm* root_sdm = nullptr;
    int val_sdm;
    cout << "Enter numbers to insert (-1 to stop): ";
    while (true) {
        cin >> val_sdm;
        if (val_sdm == -1)
            break;
        root_sdm = insert_sdm(root_sdm, val_sdm);
    }
    return root_sdm;
}

// Inorder traversal (for understanding BST structure)
void inorder_sdm(Node_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return;
    inorder_sdm(root_sdm->left_sdm);
    cout << root_sdm->data_sdm << " ";
    inorder_sdm(root_sdm->right_sdm);
}

// Menu-driven main function
int main() {
    Node_sdm* root_sdm = nullptr;
    int choice_sdm, val_sdm;

    do {
        cout << "\n--- Binary Search Tree using Linked List ---\n";
        cout << "1. Create BST\n";
        cout << "2. Insert Node\n";
        cout << "3. Delete Node\n";
        cout << "4. Display Levelwise\n";
        cout << "5. Display Inorder Traversal\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
        case 1:
            root_sdm = createBST_sdm();
            break;

        case 2:
            cout << "Enter value to insert: ";
            cin >> val_sdm;
            root_sdm = insert_sdm(root_sdm, val_sdm);
            break;

        case 3:
            cout << "Enter value to delete: ";
            cin >> val_sdm;
            root_sdm = deleteNode_sdm(root_sdm, val_sdm);
            break;

        case 4:
            levelOrder_sdm(root_sdm);
            break;

        case 5:
            cout << "Inorder Traversal (sorted order): ";
            inorder_sdm(root_sdm);
            cout << endl;
            break;

        case 6:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice_sdm != 6);

    return 0;
}
