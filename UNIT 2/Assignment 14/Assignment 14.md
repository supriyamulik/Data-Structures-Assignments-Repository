# Assignment 14  

## Title  
**In the Second Year Computer Engineering class, there are two groups of students based on their favorite sports: 
●	Set A includes students who like Cricket.  
●	Set B includes students who like Football.  
Write a C++ program to represent these two sets using linked lists and perform the following operations:  
a) Find and display the set of students who like both Cricket and Football.  
b) Find and display the set of students who like either Cricket or Football, but not both.  
c) Display the number of students who like neither Cricket nor Football.**

---

## Theory  

A **Linked List** is a dynamic data structure where nodes are connected via pointers. Each node contains:  
- **Data field** — stores the student identifier or name.  
- **Pointer field** — points to the next node.  

**Set Operations Using Linked Lists:**  

1. **Intersection (A ∩ B):**  
   Finds students who like both Cricket and Football by comparing elements in both lists.  

2. **Exclusive Union (A ⊕ B):**  
   Finds students who like either Cricket or Football, but **not both**, by including only nodes present in one list.  

3. **Neither Set Count:**  
   Calculates the number of students who do not belong to either Set A or Set B, based on the total student population.  

**Advantages of Using Linked Lists for Sets:**  
- **Dynamic size:** Lists can grow or shrink as students are added or removed.  
- **Efficient insertion/deletion:** Elements can be added or removed without shifting memory as in arrays.  
- **Supports set operations:** Easy traversal and comparison for intersection, union, and complement operations.  

## Code

```
#include <iostream>
using namespace std;

struct Node_sdm {
    int data_sdm;
    Node_sdm* next_sdm;
};

Node_sdm* getNode_sdm(int val_sdm) 
{
    Node_sdm* newNode_sdm = new Node_sdm;
    newNode_sdm->data_sdm = val_sdm;
    newNode_sdm->next_sdm = nullptr;
    return newNode_sdm;
}

void insertEnd_sdm(Node_sdm*& head_sdm, int val_sdm) {
    Node_sdm* newNode_sdm = getNode_sdm(val_sdm);
    if (!head_sdm) {
        head_sdm = newNode_sdm;
        return;
    }
    Node_sdm* temp_sdm = head_sdm;
    while (temp_sdm->next_sdm) temp_sdm = temp_sdm->next_sdm;
    temp_sdm->next_sdm = newNode_sdm;
}

void displayList_sdm(Node_sdm* head_sdm) {
    if (!head_sdm) {
        cout << "Empty\n";
        return;
    }
    Node_sdm* temp_sdm = head_sdm;
    while (temp_sdm) {
        cout << temp_sdm->data_sdm << " ";
        temp_sdm = temp_sdm->next_sdm;
    }
    cout << "\n";
}

bool exists_sdm(Node_sdm* head_sdm, int val_sdm) {
    Node_sdm* temp_sdm = head_sdm;
    while (temp_sdm) {
        if (temp_sdm->data_sdm == val_sdm) return true;
        temp_sdm = temp_sdm->next_sdm;
    }
    return false;
}

Node_sdm* intersection_sdm(Node_sdm* A_sdm, Node_sdm* B_sdm) {
    Node_sdm* result_sdm = nullptr;
    Node_sdm* temp_sdm = A_sdm;
    while (temp_sdm) {
        if (exists_sdm(B_sdm, temp_sdm->data_sdm))
            insertEnd_sdm(result_sdm, temp_sdm->data_sdm);
        temp_sdm = temp_sdm->next_sdm;
    }
    return result_sdm;
}

Node_sdm* symmetricDifference_sdm(Node_sdm* A_sdm, Node_sdm* B_sdm) {
    Node_sdm* result_sdm = nullptr;
    Node_sdm* temp_sdm = A_sdm;
    while (temp_sdm) {
        if (!exists_sdm(B_sdm, temp_sdm->data_sdm))
            insertEnd_sdm(result_sdm, temp_sdm->data_sdm);
        temp_sdm = temp_sdm->next_sdm;
    }
    temp_sdm = B_sdm;
    while (temp_sdm) {
        if (!exists_sdm(A_sdm, temp_sdm->data_sdm))
            insertEnd_sdm(result_sdm, temp_sdm->data_sdm);
        temp_sdm = temp_sdm->next_sdm;
    }
    return result_sdm;
}

// Count students not in A or B (assuming IDs from 1 to n)
int countNeither_sdm(Node_sdm* A_sdm, Node_sdm* B_sdm, int totalStudents_sdm) {
    int count_sdm = 0;
    for (int i = 1; i <= totalStudents_sdm; i++) {
        if (!exists_sdm(A_sdm, i) && !exists_sdm(B_sdm, i))
            count_sdm++;
    }
    return count_sdm;
}

int main() {
    Node_sdm* setA_sdm = nullptr; // Cricket lovers
    Node_sdm* setB_sdm = nullptr; // Football lovers

    int nA_sdm, nB_sdm, totalStudents_sdm;
    cout << "Enter total number of students in class: ";
    cin >> totalStudents_sdm;

    cout << "Enter number of students who like Cricket: ";
    cin >> nA_sdm;
    cout << "Enter their IDs: ";
    for (int i = 0; i < nA_sdm; i++) {
        int id_sdm; cin >> id_sdm;
        insertEnd_sdm(setA_sdm, id_sdm);
    }

    cout << "Enter number of students who like Football: ";
    cin >> nB_sdm;
    cout << "Enter their IDs: ";
    for (int i = 0; i < nB_sdm; i++) {
        int id_sdm; cin >> id_sdm;
        insertEnd_sdm(setB_sdm, id_sdm);
    }

    cout << "\nStudents who like both Cricket and Football: ";
    Node_sdm* both_sdm = intersection_sdm(setA_sdm, setB_sdm);
    displayList_sdm(both_sdm);

    cout << "Students who like either Cricket or Football, but not both: ";
    Node_sdm* either_sdm = symmetricDifference_sdm(setA_sdm, setB_sdm);
    displayList_sdm(either_sdm);

    int neither_sdm = countNeither_sdm(setA_sdm, setB_sdm, totalStudents_sdm);
    cout << "Number of students who like neither Cricket nor Football: " << neither_sdm << "\n";

    return 0;
}

```

##  Output
![alt text](image-3.png)
## Conclusion  

The program effectively uses **linked lists to represent student groups** based on their favorite sports. It can **find students in both sets, students in only one set, and those in neither**, demonstrating practical applications of **dynamic data structures for set operations**. This approach reflects how linked lists can efficiently manage and manipulate group data in C++.