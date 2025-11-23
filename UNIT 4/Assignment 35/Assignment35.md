# Assignment 35

## Title: Write a Program to create a Binary Tree and perform the following Recursive operations on it. a. Inorder Traversal b. Preorder Traversal c. Display Number of Leaf Nodes d. Mirror Image

## Theory

A Binary Tree is a hierarchical data structure where each node has at most two children, referred to as the left child and the right child. Unlike Binary Search Trees, there is no ordering property enforced on the nodes.

This program implements recursive operations on a binary tree:
- **Create Binary Tree**: Builds a binary tree using recursive input from the user.
- **Inorder Traversal (Recursive)**: Visits left subtree, root, then right subtree (Left → Root → Right).
- **Preorder Traversal (Recursive)**: Visits root, left subtree, then right subtree (Root → Left → Right).
- **Count Leaf Nodes**: Recursively counts nodes that have no children.
- **Mirror Image**: Recursively swaps left and right subtrees to create a mirror image.

These recursive operations demonstrate fundamental tree traversals and modifications in computer science.

## Code

```cpp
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
```

## Output
![alt text](image.png)
Sample output from running the program:

```
--- Binary Tree Menu (Recursive) ---
1. Create Binary Tree
2. Inorder Traversal
3. Preorder Traversal
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 1
Enter node value (-1 for no node): 1
Enter left child of 1: 2
Enter left child of 2: 4
Enter left child of 4: -1
Enter right child of 4: -1
Enter right child of 2: 5
Enter left child of 5: -1
Enter right child of 5: -1
Enter right child of 1: 3
Enter left child of 3: 6
Enter left child of 6: -1
Enter right child of 6: -1
Enter right child of 3: 7
Enter left child of 7: -1
Enter right child of 7: -1

--- Binary Tree Menu (Recursive) ---
1. Create Binary Tree
2. Inorder Traversal
3. Preorder Traversal
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 2
Inorder Traversal: 4 2 5 1 6 3 7

--- Binary Tree Menu (Recursive) ---
1. Create Binary Tree
2. Inorder Traversal
3. Preorder Traversal
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 3
Preorder Traversal: 1 2 4 5 3 6 7

--- Binary Tree Menu (Recursive) ---
1. Create Binary Tree
2. Inorder Traversal
3. Preorder Traversal
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 4
Number of Leaf Nodes: 4

--- Binary Tree Menu (Recursive) ---
1. Create Binary Tree
2. Inorder Traversal
3. Preorder Traversal
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 5
Mirror image created successfully.

--- Binary Tree Menu (Recursive) ---
1. Create Binary Tree
2. Inorder Traversal
3. Preorder Traversal
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 2
Inorder Traversal: 7 3 6 1 5 2 4

--- Binary Tree Menu (Recursive) ---
1. Create Binary Tree
2. Inorder Traversal
3. Preorder Traversal
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 6
Exiting program...
```

## Conclusion

This program successfully demonstrates recursive binary tree operations including creation, traversals, leaf node counting, and mirror image creation. The recursive implementations provide elegant solutions for tree manipulations, though they may encounter stack overflow for very deep trees. Understanding these recursive patterns is crucial for mastering tree data structures and algorithms in computer science.
