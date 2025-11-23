# Assignment 32

## Write a program to perform Binary Search Tree (BST) operations (Count the total number of nodes, Compute the height of the BST, Mirror Image)

## Theory

A Binary Search Tree (BST) is a hierarchical data structure where each node has at most two children, referred to as the left and right child. The key property is that for any node, all elements in its left subtree are less than the node, and all elements in its right subtree are greater than the node.

This program implements additional BST operations beyond basic insertion and traversal:
- **Count Nodes**: Recursively counts the total number of nodes in the tree.
- **Compute Height**: Calculates the height of the tree, defined as the longest path from the root to a leaf.
- **Mirror Image**: Creates a mirror image of the tree by swapping left and right subtrees recursively.

These operations demonstrate tree traversal techniques and property calculations essential for understanding tree structures.

## Code

```cpp
#include<iostream>
using namespace std;

struct Node_sdm{
    int data_sdm;
    Node_sdm *left_sdm;
    Node_sdm *right_sdm;
};
Node_sdm* createNode_sdm(int value_sdm)
{
    Node_sdm* newNode_sdm = new Node_sdm;
    newNode_sdm->data_sdm = value_sdm;
    newNode_sdm->left_sdm = newNode_sdm->right_sdm = NULL;

    return newNode_sdm;
}
Node_sdm* insert_sdm(Node_sdm* root_sdm, int value_sdm)
{
    if(root_sdm == nullptr)
    {
        return createNode_sdm(value_sdm);
    }
    if(value_sdm < root_sdm->data_sdm)
        root_sdm->left_sdm = insert_sdm(root_sdm->left_sdm, value_sdm);

    else if(value_sdm > root_sdm->data_sdm)
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm, value_sdm);

    return root_sdm;
}
int countNodes_sdm(Node_sdm* root_sdm)
{
    int leftCount_sdm, rightCount_sdm, total_sdm;
    if(root_sdm==NULL)
    {
        return 0;
    }
    leftCount_sdm = countNodes_sdm(root_sdm->left_sdm);
    rightCount_sdm = countNodes_sdm(root_sdm->right_sdm);

    return 1+leftCount_sdm+rightCount_sdm;
}
int height_sdm(Node_sdm* root_sdm)
{
    if(root_sdm == nullptr)
        return 0;

    int leftHeight_sdm = height_sdm(root_sdm->left_sdm);
    int rightHeight_sdm = height_sdm(root_sdm->right_sdm);

    if(leftHeight_sdm > rightHeight_sdm)
        return leftHeight_sdm+1;
    else
        return rightHeight_sdm+1;
}
void mirror_sdm(Node_sdm* root_sdm)
{
    if(root_sdm == nullptr)
    {
        return;
    }
    Node_sdm* temp_sdm = root_sdm->left_sdm;
    root_sdm->left_sdm = root_sdm->right_sdm;
    root_sdm->right_sdm = temp_sdm;

    mirror_sdm(root_sdm->left_sdm);
    mirror_sdm(root_sdm->right_sdm);
}
void inorder_sdm(Node_sdm* root_sdm)
{
    if(root_sdm==nullptr)
    {
        return;
    }
    inorder_sdm(root_sdm->left_sdm);
    cout<<root_sdm->data_sdm<<" ";
    inorder_sdm(root_sdm->right_sdm);
}
int main()
{
    Node_sdm* root_sdm = nullptr;
    int choice_sdm, value_sdm;

    while(true)
    {
        cout << "\n--- Binary Search Tree Operations ---";
        cout << "\n1. Insert";
        cout << "\n2. Count Nodes";
        cout << "\n3. Compute Height";
        cout << "\n4. Mirror Image";
        cout << "\n5. Display Inorder";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice_sdm;

        switch(choice_sdm)
        {
            case 1:
                cout<<"Enter value to insert: ";
                cin>>value_sdm;
                root_sdm = insert_sdm(root_sdm, value_sdm);
                break;

            case 2:
                cout<<"Total number of nodes: "<<countNodes_sdm(root_sdm)<<endl;
                break;

            case 3:
                cout<<"Height of BST: "<<height_sdm(root_sdm)<<endl;
                break;
            case 4:
                mirror_sdm(root_sdm);
                cout<<"Mirror image created successfully!!"<<endl;
            case 5:
                cout<<"Inorder Travercel : ";
                inorder_sdm(root_sdm);
                cout<<endl;
                break;
            case 6:
                cout<<"Existing...";
                break;
            default:
                cout<<"Invalid choice entered";

            }
    }
    return 0;
}
```

## Output

Sample output from running the program:
![alt text](image.png)
```
--- Binary Search Tree Operations ---
1. Insert
2. Count Nodes
3. Compute Height
4. Mirror Image
5. Display Inorder
6. Exit
Enter your choice: 1
Enter value to insert: 50

--- Binary Search Tree Operations ---
1. Insert
2. Count Nodes
3. Compute Height
4. Mirror Image
5. Display Inorder
6. Exit
Enter your choice: 1
Enter value to insert: 30

--- Binary Search Tree Operations ---
1. Insert
2. Count Nodes
3. Compute Height
4. Mirror Image
5. Display Inorder
6. Exit
Enter your choice: 1
Enter value to insert: 70

--- Binary Search Tree Operations ---
1. Insert
2. Count Nodes
3. Compute Height
4. Mirror Image
5. Display Inorder
6. Exit
Enter your choice: 2
Total number of nodes: 3

--- Binary Search Tree Operations ---
1. Insert
2. Count Nodes
3. Compute Height
4. Mirror Image
5. Display Inorder
6. Exit
Enter your choice: 3
Height of BST: 2

--- Binary Search Tree Operations ---
1. Insert
2. Count Nodes
3. Compute Height
4. Mirror Image
5. Display Inorder
6. Exit
Enter your choice: 5
Inorder Travercel : 30 50 70

--- Binary Search Tree Operations ---
1. Insert
2. Count Nodes
3. Compute Height
4. Mirror Image
5. Display Inorder
6. Exit
Enter your choice: 4
Mirror image created successfully!!
Inorder Travercel : 70 50 30

--- Binary Search Tree Operations ---
1. Insert
2. Count Nodes
3. Compute Height
4. Mirror Image
5. Display Inorder
6. Exit
Enter your choice: 6
Existing...
```

## Conclusion

This program effectively demonstrates advanced Binary Search Tree operations including node counting, height calculation, and mirror image creation. The recursive implementations ensure correct traversal and modification of the tree structure. These operations are crucial for analyzing tree properties and performing transformations, showcasing the versatility of BSTs in data management and algorithmic problem-solving.
