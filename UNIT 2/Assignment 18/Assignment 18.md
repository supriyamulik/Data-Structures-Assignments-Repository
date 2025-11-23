# Assignment 18

## Title  
**Write a C++ program to implement Bubble Sort using a Doubly Linked List.**

---

## Theory  

A **Doubly Linked List (DLL)** is a data structure where each node contains:  
1. **Data field** — stores the value of the node.  
2. **Pointer fields** — `prev` points to the previous node, `next` points to the next node.  

**Bubble Sort** is a simple sorting algorithm that repeatedly steps through the list, compares adjacent elements, and swaps them if they are in the wrong order.  

**Algorithm for Bubble Sort on Doubly Linked List:**  
1. Start from the head of the DLL.  
2. Compare the current node’s data with the next node’s data.  
3. If the current node’s data is greater than the next node’s, swap the data.  
4. Move to the next node and repeat step 2 until the end of the list.  
5. Repeat steps 1–4 until no swaps are required (list is sorted).  

**Advantages of DLL in Bubble Sort:**  
- Can traverse both forwards and backwards.  
- Easy swapping of node data.  
- Dynamic size adjustment without shifting elements as in arrays.

---
## Code
```
#include <iostream>
#include <cstdlib>   // for rand()
using namespace std;

typedef struct Node_sdm {
    int data_sdm;
    struct Node_sdm* prev_sdm;
    struct Node_sdm* next_sdm;
} *DNode_sdm;

DNode_sdm createNode_sdm(int data_sdm) {
    DNode_sdm newNode_sdm = new Node_sdm;
    newNode_sdm->data_sdm = data_sdm;
    newNode_sdm->prev_sdm = nullptr;
    newNode_sdm->next_sdm = nullptr;
    return newNode_sdm;
}

void insertEnd_sdm(DNode_sdm &head_sdm, int data_sdm) {
    DNode_sdm newNode_sdm = createNode_sdm(data_sdm);
    if (head_sdm == nullptr) {
        head_sdm = newNode_sdm;
        return;
    }
    DNode_sdm temp_sdm = head_sdm;
    while (temp_sdm->next_sdm)
        temp_sdm = temp_sdm->next_sdm;
    temp_sdm->next_sdm = newNode_sdm;
    newNode_sdm->prev_sdm = temp_sdm;
}

void display_sdm(DNode_sdm head_sdm) {
    DNode_sdm temp_sdm = head_sdm;
    while (temp_sdm) {
        cout << temp_sdm->data_sdm << " ";
        temp_sdm = temp_sdm->next_sdm;
    }
    cout << endl;
}

void bubbleSort_sdm(DNode_sdm head_sdm) {
    if (!head_sdm) return;

    bool swapped_sdm;
    DNode_sdm ptr1_sdm;
    DNode_sdm lptr_sdm = nullptr;

    do {
        swapped_sdm = false;
        ptr1_sdm = head_sdm;

        while (ptr1_sdm->next_sdm != lptr_sdm) {
            if (ptr1_sdm->data_sdm > ptr1_sdm->next_sdm->data_sdm) {
                int temp_sdm = ptr1_sdm->data_sdm;
                ptr1_sdm->data_sdm = ptr1_sdm->next_sdm->data_sdm;
                ptr1_sdm->next_sdm->data_sdm = temp_sdm;
                swapped_sdm = true;
            }
            ptr1_sdm = ptr1_sdm->next_sdm;
        }
        lptr_sdm = ptr1_sdm;
    } while (swapped_sdm);
}

int main() {
    DNode_sdm head_sdm = nullptr;
    int n_sdm;

    cout << "Enter number of elements: ";
    cin >> n_sdm;

    // Dynamically allocate array for random numbers
    int* arr_sdm = new int[n_sdm];

    // Generate random numbers between 0 and 99
    for (int i = 0; i < n_sdm; i++) {
        arr_sdm[i] = rand() % 100;
        insertEnd_sdm(head_sdm, arr_sdm[i]);
    }

    cout << "\nDoubly Linked List before sorting:\n";
    display_sdm(head_sdm);

    bubbleSort_sdm(head_sdm);

    cout << "\nDoubly Linked List after Bubble Sort:\n";
    display_sdm(head_sdm);

    delete[] arr_sdm; // free dynamic memory
    return 0;
}

```
## Output
![alt text](image-1.png)
## Conclusion  

Bubble Sort using a Doubly Linked List efficiently sorts elements while taking advantage of bidirectional traversal. This approach demonstrates the flexibility of DLLs in implementing simple sorting algorithms without using extra memory.