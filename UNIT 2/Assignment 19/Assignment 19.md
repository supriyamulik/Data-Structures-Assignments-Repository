
# Assignment 19

## Title  
**Write a C++ program to create a Doubly Linked List and perform the following operations:**  
1. **Insertion** (at beginning, at end, at a given position)  
2. **Deletion** (from beginning, from end, from a given position)  

---

## Theory  

A **Doubly Linked List (DLL)** is a dynamic data structure consisting of nodes where each node contains:  
1. **Data field** — stores the value.  
2. **Pointer fields** — `prev` points to the previous node, `next` points to the next node.  

**Operations on DLL:**  

**Insertion:**  
- **At beginning:** New node’s `next` points to current head; head’s `prev` updated; head updated.  
- **At end:** Traverse to last node; last node’s `next` points to new node; new node’s `prev` points to last node.  
- **At given position:** Traverse to the node before position; adjust `next` and `prev` pointers to insert new node.  

**Deletion:**  
- **From beginning:** Update head to head->next; set head->prev to nullptr; delete old head.  
- **From end:** Traverse to last node; last node’s `prev`’s `next` set to nullptr; delete last node.  
- **From given position:** Traverse to node at position; update `prev` and `next` of adjacent nodes; delete the node.  

**Advantages of DLL:**  
- Bidirectional traversal (forward & backward).  
- Efficient insertion/deletion anywhere in the list.  
- Dynamic size, no need to predefine list size.  

**Algorithm:**  
1. Start with an empty DLL.  
2. For **insertion**, check position and update pointers accordingly.  
3. For **deletion**, locate the node and adjust surrounding node pointers.  
4. Repeat operations as needed.  
5. Display list after every operation.  

---
## Code
```
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Node_sdm {
    int data_sdm;
    Node_sdm* prev_sdm;
    Node_sdm* next_sdm;
};


// Create a new node
Node_sdm* getNode_sdm(int val_sdm) {
    Node_sdm* newNode_sdm = new Node_sdm;
    newNode_sdm->data_sdm = val_sdm;
    newNode_sdm->prev_sdm = newNode_sdm->next_sdm = nullptr;
    return newNode_sdm;
}

// Insert at beginning
void insertBegin_sdm(Node_sdm*& head_sdm, int val_sdm) {
    Node_sdm* newNode_sdm = getNode_sdm(val_sdm);
    newNode_sdm->next_sdm = head_sdm;
    if (head_sdm) head_sdm->prev_sdm = newNode_sdm;
    head_sdm = newNode_sdm;
}

// Insert at end
void insertEnd_sdm(Node_sdm*& head_sdm, int val_sdm) {
    Node_sdm* newNode_sdm = getNode_sdm(val_sdm);
    if (!head_sdm) {
        head_sdm = newNode_sdm;
        return;
    }
    Node_sdm* temp_sdm = head_sdm;
    while (temp_sdm->next_sdm) temp_sdm = temp_sdm->next_sdm;
    temp_sdm->next_sdm = newNode_sdm;
    newNode_sdm->prev_sdm = temp_sdm;
}

// Insert at specific position (1-based)
void insertPos_sdm(Node_sdm*& head_sdm, int pos_sdm, int val_sdm) {
    if (pos_sdm <= 1 || !head_sdm) {
        insertBegin_sdm(head_sdm, val_sdm);
        return;
    }
    Node_sdm* temp_sdm = head_sdm;
    for (int i = 1; temp_sdm->next_sdm && i < pos_sdm - 1; i++)
        temp_sdm = temp_sdm->next_sdm;
    Node_sdm* newNode_sdm = getNode_sdm(val_sdm);
    newNode_sdm->next_sdm = temp_sdm->next_sdm;
    newNode_sdm->prev_sdm = temp_sdm;
    if (temp_sdm->next_sdm) temp_sdm->next_sdm->prev_sdm = newNode_sdm;
    temp_sdm->next_sdm = newNode_sdm;
}

// Delete from beginning
void deleteBegin_sdm(Node_sdm*& head_sdm) {
    if (!head_sdm) return;
    Node_sdm* temp_sdm = head_sdm;
    head_sdm = head_sdm->next_sdm;
    if (head_sdm) head_sdm->prev_sdm = nullptr;
    delete temp_sdm;
}

// Delete from end
void deleteEnd_sdm(Node_sdm*& head_sdm) {
    if (!head_sdm) return;
    Node_sdm* temp_sdm = head_sdm;
    while (temp_sdm->next_sdm) temp_sdm = temp_sdm->next_sdm;
    if (temp_sdm->prev_sdm) temp_sdm->prev_sdm->next_sdm = nullptr;
    else head_sdm = nullptr;
    delete temp_sdm;
}

// Delete from specific position (1-based)
void deletePos_sdm(Node_sdm*& head_sdm, int pos_sdm) {
    if (!head_sdm) return;
    if (pos_sdm == 1) {
        deleteBegin_sdm(head_sdm);
        return;
    }
    Node_sdm* temp_sdm = head_sdm;
    for (int i = 1; temp_sdm && i < pos_sdm; i++) temp_sdm = temp_sdm->next_sdm;
    if (!temp_sdm) return;
    if (temp_sdm->prev_sdm) temp_sdm->prev_sdm->next_sdm = temp_sdm->next_sdm;
    if (temp_sdm->next_sdm) temp_sdm->next_sdm->prev_sdm = temp_sdm->prev_sdm;
    delete temp_sdm;
}

// Display list
void display_sdm(Node_sdm* head_sdm) {
    if (!head_sdm) {
        cout << "List is empty.\n";
        return;
    }
    Node_sdm* temp_sdm = head_sdm;
    cout << "List: ";
    while (temp_sdm) {
        cout << temp_sdm->data_sdm << " ";
        temp_sdm = temp_sdm->next_sdm;
    }
    cout << endl;
}


int main() {
    srand(time(NULL));  // Seed for random numbers
    Node_sdm* head_sdm = nullptr;
    int numElements_sdm;
    
    cout << "Enter number of elements to generate randomly: ";
    cin >> numElements_sdm;
    
    // Generate and insert random numbers (0-99) at the end
    for (int i = 0; i < numElements_sdm; i++) {
        int randVal_sdm = rand() % 100;  // Random number between 0 and 99
        insertEnd_sdm(head_sdm, randVal_sdm);
    }
    
    cout << "Initial list generated with " << numElements_sdm << " random elements.\n";
    display_sdm(head_sdm);
    
    int choice_sdm, val_sdm, pos_sdm;
    
    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Display\n";
        cout << "2. Insert at Beginning\n";
        cout << "3. Insert at End\n";
        cout << "4. Insert at Position\n";
        cout << "5. Delete at Beginning\n";
        cout << "6. Delete at End\n";
        cout << "7. Delete at Position\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice_sdm;
        
        switch (choice_sdm) {
            case 1: display_sdm(head_sdm); break;
            case 2: cout << "Enter value: "; cin >> val_sdm; insertBegin_sdm(head_sdm, val_sdm); break;
            case 3: cout << "Enter value: "; cin >> val_sdm; insertEnd_sdm(head_sdm, val_sdm); break;
            case 4: cout << "Enter position and value: "; cin >> pos_sdm >> val_sdm; insertPos_sdm(head_sdm, pos_sdm, val_sdm); break;
            case 5: deleteBegin_sdm(head_sdm); break;
            case 6: deleteEnd_sdm(head_sdm); break;
            case 7: cout << "Enter position: "; cin >> pos_sdm; deletePos_sdm(head_sdm, pos_sdm); break;
            case 8: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice_sdm != 8);
    
    return 0;
}
```
## Output
![alt text](image.png)
## Conclusion  

Doubly Linked Lists provide a flexible way to store and manage data.  
They allow efficient insertion and deletion at any position and bidirectional traversal, making them suitable for various applications like text editors, browsers’ history, and memory management.