# Assignment 33

## Write a Program to create a Binary Tree Search and Find Minimum/Maximum in BST

## Theory

A Binary Search Tree (BST) is a node-based binary tree data structure which has the following properties:
- The left subtree of a node contains only nodes with keys lesser than the node's key.
- The right subtree of a node contains only nodes with keys greater than the node's key.
- The left and right subtree each must also be a binary search tree.

This program creates a BST and provides functionality to find the minimum and maximum values in the tree. The minimum value is found by traversing to the leftmost node, while the maximum value is found by traversing to the rightmost node. These operations are O(h) where h is the height of the tree.

## Code

```cpp
#include<iostream>
using namespace std;

struct Node_sdm{
    int data_sdm;
    Node_sdm* left_sdm;
    Node_sdm* right_sdm;
};
Node_sdm* createNode_sdm(int value_sdm)
{
    Node_sdm* newNode_sdm = new Node_sdm();
    newNode_sdm->data_sdm = value_sdm;
    newNode_sdm->left_sdm=newNode_sdm->right_sdm=nullptr;
    return newNode_sdm;
}
Node_sdm* insert_sdm(Node_sdm* root_sdm, int value_sdm)
{
    if(root_sdm==nullptr)
    {
        return createNode_sdm(value_sdm);
    }
    if(value_sdm < root_sdm->data_sdm)
        root_sdm->left_sdm = insert_sdm(root_sdm->left_sdm, value_sdm);
    else if(value_sdm > root_sdm->data_sdm)
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm, value_sdm);

    return root_sdm;
}
Node_sdm* findMin_sdm(Node_sdm* root_sdm)
{
    if(root_sdm == nullptr)
        return nullptr;

    else if(root_sdm->left_sdm == nullptr)
        return root_sdm;

    else
        return findMin_sdm(root_sdm->left_sdm);
}
Node_sdm* findMax_sdm(Node_sdm* root_sdm)
{
    if(root_sdm == nullptr)
        return nullptr;
    else if(root_sdm->right_sdm == nullptr)
        return root_sdm;
    else
        return findMax_sdm(root_sdm->right_sdm);
}
void inorder_sdm(Node_sdm* root_sdm)
{
    if(root_sdm!=nullptr)
    {
        inorder_sdm(root_sdm->left_sdm);
        cout<<root_sdm->data_sdm<<" ";
        inorder_sdm(root_sdm->right_sdm);
    }
}
int main() {
    Node_sdm* root_sdm = nullptr;
    int choice_sdm, value_sdm;

    do {
        cout << "\n--- Binary Search Tree Menu ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Display Inorder Traversal\n";
        cout << "3. Find Minimum Value\n";
        cout << "4. Find Maximum Value\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value_sdm;
                root_sdm = insert_sdm(root_sdm, value_sdm);
                cout << "Node inserted successfully.\n";
                break;

            case 2:
                cout << "Inorder Traversal: ";
                inorder_sdm(root_sdm);
                cout << endl;
                break;

            case 3: {
                Node_sdm* minNode_sdm = findMin_sdm(root_sdm);
                if (minNode_sdm)
                    cout << "Minimum value in BST: " << minNode_sdm->data_sdm << endl;
                else
                    cout << "Tree is empty.\n";
                break;
            }

            case 4: {
                Node_sdm* maxNode_sdm = findMax_sdm(root_sdm);
                if (maxNode_sdm)
                    cout << "Maximum value in BST: " << maxNode_sdm->data_sdm << endl;
                else
                    cout << "Tree is empty.\n";
                break;
            }

            case 5:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice_sdm != 5);

    return 0;
}
```

## Output
![alt text](image.png)
Sample output from running the program:

```
--- Binary Search Tree Menu ---
1. Insert Node
2. Display Inorder Traversal
3. Find Minimum Value
4. Find Maximum Value
5. Exit
Enter your choice: 1
Enter value to insert: 50
Node inserted successfully.

--- Binary Search Tree Menu ---
1. Insert Node
2. Display Inorder Traversal
3. Find Minimum Value
4. Find Maximum Value
5. Exit
Enter your choice: 1
Enter value to insert: 30
Node inserted successfully.

--- Binary Search Tree Menu ---
1. Insert Node
2. Display Inorder Traversal
3. Find Minimum Value
4. Find Maximum Value
5. Exit
Enter your choice: 1
Enter value to insert: 70
Node inserted successfully.

--- Binary Search Tree Menu ---
1. Insert Node
2. Display Inorder Traversal
3. Find Minimum Value
4. Find Maximum Value
5. Exit
Enter your choice: 2
Inorder Traversal: 30 50 70

--- Binary Search Tree Menu ---
1. Insert Node
2. Display Inorder Traversal
3. Find Minimum Value
4. Find Maximum Value
5. Exit
Enter your choice: 3
Minimum value in BST: 30

--- Binary Search Tree Menu ---
1. Insert Node
2. Display Inorder Traversal
3. Find Minimum Value
4. Find Maximum Value
5. Exit
Enter your choice: 4
Maximum value in BST: 70

--- Binary Search Tree Menu ---
1. Insert Node
2. Display Inorder Traversal
3. Find Minimum Value
4. Find Maximum Value
5. Exit
Enter your choice: 5
Exiting program...
```

## Conclusion

This program successfully implements a Binary Search Tree with insertion and minimum/maximum finding capabilities. The BST property ensures that finding min/max is efficient by traversing to the leftmost or rightmost nodes respectively. The inorder traversal confirms the sorted nature of the BST. This assignment demonstrates fundamental BST operations and their practical implementation in C++.
