# Assignment 36

## Write a program, using trees, to assign the roll nos. to the students of your class as per their previous years result. i.e topper will be roll no. 1

## Theory

This program uses a Binary Search Tree (BST) to assign roll numbers to students based on their previous year's marks. The topper (highest marks) gets roll number 1, followed by the next highest, and so on.

A Binary Search Tree is a binary tree data structure where each node has at most two children, and for each node, all elements in its left subtree are less than the node, and all elements in its right subtree are greater than the node. This property allows for efficient insertion and traversal.

The program:
- Inserts students into a BST based on their marks (higher marks go to the right).
- Performs a reverse inorder traversal (right-root-left) to assign roll numbers starting from 1 for the highest marks.

This approach ensures that students are ranked in descending order of marks, with the topper getting roll number 1.

## Code

```cpp
/*
Write a program, using trees, to assign the roll nos. to the students of your
lass as per their previous years result. i.e topper will be roll no. 1
*/
#include<iostream>
using namespace std;
struct Node_sdm{
    string name_sdm;
    int marks_sdm;
    Node_sdm* left_sdm;
    Node_sdm* right_sdm;
};

Node_sdm* createNode_sdm(string name_sdm, int marks_sdm)
{
    Node_sdm* newNode_sdm = new Node_sdm();
    newNode_sdm->name_sdm = name_sdm;
    newNode_sdm->marks_sdm = marks_sdm;
    newNode_sdm->left_sdm=newNode_sdm->right_sdm=nullptr;

    return newNode_sdm;
}
Node_sdm* insert_sdm(Node_sdm* root_sdm, string name_sdm, int marks_sdm)
{
    if(root_sdm == nullptr)
        return createNode_sdm(name_sdm,marks_sdm);

    if(marks_sdm < root_sdm->marks_sdm)
        root_sdm->left_sdm=insert_sdm(root_sdm->left_sdm, name_sdm, marks_sdm);

    else
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm,name_sdm,marks_sdm);

    return root_sdm;
}

void assignRoll_sdm(Node_sdm* root_sdm, int &roll_sdm)
{
    if(root_sdm==nullptr)
        return;
    assignRoll_sdm(root_sdm->right_sdm, roll_sdm);

    cout << "Roll No. " << roll_sdm++ << " -> " << root_sdm->name_sdm << " (Marks: " << root_sdm->marks_sdm << ")\n";
    assignRoll_sdm(root_sdm->left_sdm, roll_sdm);
}
int main() {
    Node_sdm* root_sdm = nullptr;
    int n_sdm;
    cout << "Enter number of students: ";
    cin >> n_sdm;

    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
        string name_sdm;
        int marks_sdm;
        cout << "\nEnter name of student " << i_sdm + 1 << ": ";
        cin >> name_sdm;
        cout << "Enter marks of " << name_sdm << ": ";
        cin >> marks_sdm;
        root_sdm = insert_sdm(root_sdm, name_sdm, marks_sdm);
    }

    cout << "\n--- Roll Numbers Based on Marks ---\n";
    int roll_sdm = 1;
    assignRoll_sdm(root_sdm, roll_sdm);

    return 0;
}
```

## Output
![alt text](image.png)
Sample output from running the program:

```
Enter number of students: 5

Enter name of student 1: Alice
Enter marks of Alice: 85

Enter name of student 2: Bob
Enter marks of Bob: 92

Enter name of student 3: Charlie
Enter marks of Charlie: 78

Enter name of student 4: David
Enter marks of David: 96

Enter name of student 5: Eve
Enter marks of Eve: 88

--- Roll Numbers Based on Marks ---
Roll No. 1 -> David (Marks: 96)
Roll No. 2 -> Bob (Marks: 92)
Roll No. 3 -> Eve (Marks: 88)
Roll No. 4 -> Alice (Marks: 85)
Roll No. 5 -> Charlie (Marks: 78)
```

## Conclusion

This program effectively uses a Binary Search Tree to rank students based on their marks and assign roll numbers accordingly. The BST insertion ensures that students are stored in a way that allows for efficient reverse inorder traversal to assign roll numbers from highest to lowest marks. This approach demonstrates the practical application of tree data structures in real-world scenarios like student ranking systems.
