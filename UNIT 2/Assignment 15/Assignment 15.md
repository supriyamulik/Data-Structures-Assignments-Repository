# Assignment 15

## Title  
**Write a C++ program to store a binary number using a doubly linked list. Implement the following functions:  
a) Calculate and display the 1’s complement and 2’s complement of the stored binary number.  
b) Perform addition of two binary numbers represented using doubly linked lists and display the result.**

---

## Theory  

A **Doubly Linked List (DLL)** is a data structure where each node contains:  
1. **Data field** — stores the binary digit (0 or 1).  
2. **Pointer fields** — `prev` points to the previous node and `next` points to the next node.  

**Operations Implemented:**  

1. **1’s Complement:**  
   Flips each bit of the binary number (0 → 1, 1 → 0).  

2. **2’s Complement:**  
   Obtained by adding 1 to the 1’s complement of the binary number.  

3. **Binary Addition:**  
   Adds two binary numbers represented as doubly linked lists.  
   - Traverses both lists from the least significant bit (tail) to the most significant bit (head).  
   - Carries are handled appropriately to produce the correct sum.  

**Advantages of Using DLL for Binary Numbers:**  
- Easy traversal in both directions (forward and backward).  
- Efficient insertion or deletion of bits at any position.  
- Suitable for arithmetic operations like addition and complement calculations.  

## Code
```
#include <iostream>
using namespace std;

// Node structure for doubly linked list
struct Node_sdm {
    int data_sdm;
    Node_sdm* prev_sdm;
    Node_sdm* next_sdm;
};

// Function to insert a bit at the end
void insertEnd_sdm(Node_sdm*& head_sdm, int data_sdm) {
    Node_sdm* newNode_sdm = new Node_sdm{data_sdm, nullptr, nullptr};
    if (!head_sdm) {
        head_sdm = newNode_sdm;
        return;
    }
    Node_sdm* temp_sdm = head_sdm;
    while (temp_sdm->next_sdm)
        temp_sdm = temp_sdm->next_sdm;
    temp_sdm->next_sdm = newNode_sdm;
    newNode_sdm->prev_sdm = temp_sdm;
}

// Function to display the binary number
void display_sdm(Node_sdm* head_sdm) {
    while (head_sdm) {
        cout << head_sdm->data_sdm;
        head_sdm = head_sdm->next_sdm;
    }
    cout << endl;
}

// Function to create a copy of a linked list
Node_sdm* copyList_sdm(Node_sdm* head_sdm) {
    Node_sdm* newHead_sdm = nullptr;
    while (head_sdm) {
        insertEnd_sdm(newHead_sdm, head_sdm->data_sdm);
        head_sdm = head_sdm->next_sdm;
    }
    return newHead_sdm;
}

// Function to calculate 1's complement
void onesComplement_sdm(Node_sdm* head_sdm) {
    while (head_sdm) {
        head_sdm->data_sdm = (head_sdm->data_sdm == 0) ? 1 : 0;
        head_sdm = head_sdm->next_sdm;
    }
}

// Function to calculate 2's complement
void twosComplement_sdm(Node_sdm*& head_sdm) {
    onesComplement_sdm(head_sdm);

    Node_sdm* temp_sdm = head_sdm;
    while (temp_sdm->next_sdm)
        temp_sdm = temp_sdm->next_sdm;  // move to last node

    int carry_sdm = 1;
    while (temp_sdm && carry_sdm) {
        int sum_sdm = temp_sdm->data_sdm + carry_sdm;
        temp_sdm->data_sdm = sum_sdm % 2;
        carry_sdm = sum_sdm / 2;
        temp_sdm = temp_sdm->prev_sdm;
    }

    // If carry still remains, add a new bit at the beginning
    if (carry_sdm) {
        Node_sdm* newNode_sdm = new Node_sdm{1, nullptr, head_sdm};
        head_sdm->prev_sdm = newNode_sdm;
        head_sdm = newNode_sdm;
    }
}

// Function to add two binary numbers
Node_sdm* addBinary_sdm(Node_sdm* h1_sdm, Node_sdm* h2_sdm) {
    // Move to last nodes
    Node_sdm* t1_sdm = h1_sdm;
    Node_sdm* t2_sdm = h2_sdm;
    while (t1_sdm->next_sdm) t1_sdm = t1_sdm->next_sdm;
    while (t2_sdm->next_sdm) t2_sdm = t2_sdm->next_sdm;

    Node_sdm* result_sdm = nullptr;
    int carry_sdm = 0;

    while (t1_sdm || t2_sdm || carry_sdm) {
        int sum_sdm = carry_sdm;
        if (t1_sdm) { sum_sdm += t1_sdm->data_sdm; t1_sdm = t1_sdm->prev_sdm; }
        if (t2_sdm) { sum_sdm += t2_sdm->data_sdm; t2_sdm = t2_sdm->prev_sdm; }

        insertEnd_sdm(result_sdm, sum_sdm % 2);
        carry_sdm = sum_sdm / 2;
    }

    // Reverse the result
    Node_sdm* prev_sdm = nullptr;
    Node_sdm* curr_sdm = result_sdm;
    Node_sdm* next_sdm = nullptr;
    while (curr_sdm) {
        next_sdm = curr_sdm->next_sdm;
        curr_sdm->next_sdm = prev_sdm;
        curr_sdm->prev_sdm = next_sdm;
        prev_sdm = curr_sdm;
        curr_sdm = next_sdm;
    }
    result_sdm = prev_sdm;
    return result_sdm;
}

int main() {
    Node_sdm* num1_sdm = nullptr;
    Node_sdm* num2_sdm = nullptr;

    string bin1_sdm, bin2_sdm;
    cout << "Enter first binary number: ";
    cin >> bin1_sdm;
    cout << "Enter second binary number: ";
    cin >> bin2_sdm;

    for (char c : bin1_sdm) insertEnd_sdm(num1_sdm, c - '0');
    for (char c : bin2_sdm) insertEnd_sdm(num2_sdm, c - '0');

    cout << "\nStored Binary Number 1: ";
    display_sdm(num1_sdm);

    Node_sdm* ones_sdm = copyList_sdm(num1_sdm);
    Node_sdm* twos_sdm = copyList_sdm(num1_sdm);

    onesComplement_sdm(ones_sdm);
    cout << "1's Complement: ";
    display_sdm(ones_sdm);

    twosComplement_sdm(twos_sdm);
    cout << "2's Complement: ";
    display_sdm(twos_sdm);

    cout << "\nBinary Addition Result: ";
    Node_sdm* sum_sdm = addBinary_sdm(num1_sdm, num2_sdm);
    display_sdm(sum_sdm);

    return 0;
}

```
## Output 
![alt text](image-4.png)
## Conclusion  

The program effectively uses a **Doubly Linked List** to store and manipulate binary numbers. It demonstrates how to calculate **1’s and 2’s complements** and perform **binary addition** dynamically. Using DLLs allows flexible and efficient operations on binary numbers, showcasing the practical use of pointers and dynamic memory management in C++.
