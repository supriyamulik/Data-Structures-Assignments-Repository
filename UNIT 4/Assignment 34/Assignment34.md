# Assignment 34

## Title: Write a program to perform Binary Tree operations (Create Binary Tree, Inorder/Preorder Traversal Non-Recursive, Count Leaf Nodes, Mirror Image)

## Theory

A Binary Tree is a hierarchical data structure where each node has at most two children, referred to as the left child and the right child. Unlike Binary Search Trees, there is no ordering property enforced on the nodes.

This program implements various binary tree operations:
- **Create Binary Tree**: Builds a binary tree using level-order input from the user.
- **Inorder Traversal (Non-Recursive)**: Performs inorder traversal using a stack, visiting left subtree, root, then right subtree.
- **Preorder Traversal (Non-Recursive)**: Performs preorder traversal using a stack, visiting root, left subtree, then right subtree.
- **Count Leaf Nodes**: Counts nodes that have no children using level-order traversal.
- **Mirror Image**: Creates a mirror image by swapping left and right subtrees of all nodes.

These operations demonstrate iterative tree traversals and modifications using stacks and queues.

## Code

```cpp
#include<iostream>
#include<stack>
#include<queue>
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
Node_sdm* buildTree_sdm()
{
    int data_sdm;
    cout<<"Enter root value: ";
    cin>>data_sdm;

    if(data_sdm==-1)
    {
        return nullptr;
    }
    Node_sdm* root_sdm = createNode_sdm(data_sdm);
    queue<Node_sdm*> q_sdm;
    q_sdm.push(root_sdm);

    while (!q_sdm.empty())
    {
        Node_sdm* current_sdm = q_sdm.front();
        q_sdm.pop();

        cout<<"Enter left child of "<<current_sdm->data_sdm<<"(-1 for no node): ";
        cin>>data_sdm;
        if(data_sdm != -1)
        {
            current_sdm->left_sdm = createNode_sdm(data_sdm);
            q_sdm.push(current_sdm->left_sdm);
        }
        cout<<"Enter right child of "<<current_sdm->data_sdm << ": ";
        cin>>data_sdm;
        if(data_sdm != -1)
        {
            current_sdm->right_sdm = createNode_sdm(data_sdm);
            q_sdm.push(current_sdm->right_sdm);
        }
    }
    return root_sdm;
}

void inorder_sdm(Node_sdm* root_sdm)
{
    if(!root_sdm) return;
    stack<Node_sdm*> st_sdm;
    Node_sdm* current_sdm = root_sdm;

    while (current_sdm != nullptr || !st_sdm.empty())
    {
        while (current_sdm!=nullptr)
        {
            st_sdm.push(current_sdm);
            current_sdm=current_sdm->left_sdm;
        }
        current_sdm=st_sdm.top();
        st_sdm.pop();
        cout<<current_sdm->data_sdm<<" ";
        current_sdm=current_sdm->right_sdm;
    }
}
void preorder_sdm(Node_sdm* root_sdm)
{
    if(!root_sdm) return;
    stack<Node_sdm*> st_sdm;
    st_sdm.push(root_sdm);

    while(!st_sdm.empty())
    {
        Node_sdm* current_sdm = st_sdm.top();
        st_sdm.pop();
        cout<<current_sdm->data_sdm<<" ";

        if(current_sdm->right_sdm)
            st_sdm.push(current_sdm->right_sdm);
        if(current_sdm->left_sdm)
            st_sdm.push(current_sdm->left_sdm);
    }
}
int countLeafNodes_sdm(Node_sdm* root_sdm)
{
    if(!root_sdm) return 0;
    queue<Node_sdm*> q_sdm;
    q_sdm.push(root_sdm);
    int count_sdm = 0;

    while (!q_sdm.empty())
    {
        Node_sdm* current_sdm = q_sdm.front();
        q_sdm.pop();
        if(current_sdm->left_sdm == nullptr && current_sdm->right_sdm == nullptr)
        {
            count_sdm++;
        }
        if(current_sdm->left_sdm)
            q_sdm.push(current_sdm->left_sdm);
        if(current_sdm->right_sdm)
            q_sdm.push(current_sdm->right_sdm);
    }
    return count_sdm;
}
void mirrorTree_sdm(Node_sdm* root_sdm)
{
    if(!root_sdm) return;
    queue<Node_sdm*> q_sdm;
    q_sdm.push(root_sdm);

    while (!q_sdm.empty())
    {
        Node_sdm* current_sdm = q_sdm.front();
        q_sdm.pop();

        Node_sdm* temp_sdm = current_sdm->left_sdm;
        current_sdm->left_sdm = current_sdm->right_sdm;
        current_sdm->right_sdm = temp_sdm;

        if(current_sdm->left_sdm)
            q_sdm.push(current_sdm->left_sdm);
        if(current_sdm->right_sdm)
            q_sdm.push(current_sdm->right_sdm);
        /* code */
    }
    cout<<"Mirror image created successfully.\n";

}
int main() {
    Node_sdm* root_sdm = nullptr;
    int choice_sdm;

    do {
        cout << "\n--- Binary Tree Menu ---\n";
        cout << "1. Create Binary Tree\n";
        cout << "2. Inorder Traversal (Non-Recursive)\n";
        cout << "3. Preorder Traversal (Non-Recursive)\n";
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
--- Binary Tree Menu ---
1. Create Binary Tree
2. Inorder Traversal (Non-Recursive)
3. Preorder Traversal (Non-Recursive)
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 1
Enter root value: 1
Enter left child of 1(-1 for no node): 2
Enter right child of 1: 3
Enter left child of 2(-1 for no node): 4
Enter right child of 2: 5
Enter left child of 3(-1 for no node): 6
Enter right child of 3: 7
Enter left child of 4(-1 for no node): -1
Enter right child of 4: -1
Enter left child of 5(-1 for no node): -1
Enter right child of 5: -1
Enter left child of 6(-1 for no node): -1
Enter right child of 6: -1
Enter left child of 7(-1 for no node): -1
Enter right child of 7: -1

--- Binary Tree Menu ---
1. Create Binary Tree
2. Inorder Traversal (Non-Recursive)
3. Preorder Traversal (Non-Recursive)
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 2
Inorder Traversal: 4 2 5 1 6 3 7

--- Binary Tree Menu ---
1. Create Binary Tree
2. Inorder Traversal (Non-Recursive)
3. Preorder Traversal (Non-Recursive)
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 3
Preorder Traversal: 1 2 4 5 3 6 7

--- Binary Tree Menu ---
1. Create Binary Tree
2. Inorder Traversal (Non-Recursive)
3. Preorder Traversal (Non-Recursive)
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 4
Number of Leaf Nodes: 4

--- Binary Tree Menu ---
1. Create Binary Tree
2. Inorder Traversal (Non-Recursive)
3. Preorder Traversal (Non-Recursive)
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 5
Mirror image created successfully.

--- Binary Tree Menu ---
1. Create Binary Tree
2. Inorder Traversal (Non-Recursive)
3. Preorder Traversal (Non-Recursive)
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 2
Inorder Traversal: 7 3 6 1 5 2 4

--- Binary Tree Menu ---
1. Create Binary Tree
2. Inorder Traversal (Non-Recursive)
3. Preorder Traversal (Non-Recursive)
4. Count Leaf Nodes
5. Mirror Image of Tree
6. Exit
Enter your choice: 6
Exiting program...
```

## Conclusion

This program successfully demonstrates various binary tree operations including creation, non-recursive traversals, leaf node counting, and mirror image creation. The iterative implementations using stacks and queues provide efficient alternatives to recursive approaches, avoiding potential stack overflow issues for large trees. These operations are fundamental for understanding tree data structures and their manipulations in computer science.
