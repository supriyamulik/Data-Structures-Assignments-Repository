#include <iostream>
using namespace std;

// Structure for a tree node
struct Node_sdm {
    int data_sdm;
    Node_sdm* left_sdm;
    Node_sdm* right_sdm;
};

// Function to create a new node
Node_sdm* createNode_sdm(int value_sdm) {
    Node_sdm* newNode_sdm = new Node_sdm();
    newNode_sdm->data_sdm = value_sdm;
    newNode_sdm->left_sdm = newNode_sdm->right_sdm = nullptr;
    return newNode_sdm;
}

// Function to build a binary tree recursively
Node_sdm* buildTree_sdm() {
    int data_sdm;
    cout << "Enter node value (-1 for no node): ";
    cin >> data_sdm;

    if (data_sdm == -1)
        return nullptr;

    Node_sdm* root_sdm = createNode_sdm(data_sdm);

    cout << "Enter left child of " << data_sdm << ": ";
    root_sdm->left_sdm = buildTree_sdm();

    cout << "Enter right child of " << data_sdm << ": ";
    root_sdm->right_sdm = buildTree_sdm();

    return root_sdm;
}

// a. Recursive Inorder Traversal (Left → Root → Right)
void inorder_sdm(Node_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return;
    inorder_sdm(root_sdm->left_sdm);
    cout << root_sdm->data_sdm << " ";
    inorder_sdm(root_sdm->right_sdm);
}

// b. Recursive Preorder Traversal (Root → Left → Right)
void preorder_sdm(Node_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return;
    cout << root_sdm->data_sdm << " ";
    preorder_sdm(root_sdm->left_sdm);
    preorder_sdm(root_sdm->right_sdm);
}

// c. Recursive function to count leaf nodes
int countLeafNodes_sdm(Node_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return 0;

    if (root_sdm->left_sdm == nullptr && root_sdm->right_sdm == nullptr)
        return 1;

    return countLeafNodes_sdm(root_sdm->left_sdm) + countLeafNodes_sdm(root_sdm->right_sdm);
}

// d. Recursive function to create mirror image
void mirrorTree_sdm(Node_sdm* root_sdm) {
    if (root_sdm == nullptr)
        return;

    // Swap left and right subtrees
    Node_sdm* temp_sdm = root_sdm->left_sdm;
    root_sdm->left_sdm = root_sdm->right_sdm;
    root_sdm->right_sdm = temp_sdm;

    // Recur for left and right subtrees
    mirrorTree_sdm(root_sdm->left_sdm);
    mirrorTree_sdm(root_sdm->right_sdm);
}

// Main function
int main() {
    Node_sdm* root_sdm = nullptr;
    int choice_sdm;

    do {
        cout << "\n--- Binary Tree Menu (Recursive) ---\n";
        cout << "1. Create Binary Tree\n";
        cout << "2. Inorder Traversal\n";
        cout << "3. Preorder Traversal\n";
        cout << "4. Count Leaf Nodes\n";
        cout << "5. Mirror Image of Tree\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                root_sdm = buildTree_sdm();
                break;

            case 2:
                cout << "Inorder Traversal: ";
                inorder_sdm(root_sdm);
                cout << endl;
                break;

            case 3:
                cout << "Preorder Traversal: ";
                preorder_sdm(root_sdm);
                cout << endl;
                break;

            case 4:
                cout << "Number of Leaf Nodes: " << countLeafNodes_sdm(root_sdm) << endl;
                break;

            case 5:
                mirrorTree_sdm(root_sdm);
                cout << "Mirror image created successfully.\n";
                break;

            case 6:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice_sdm != 6);

    return 0;
}
