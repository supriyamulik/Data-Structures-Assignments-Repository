# Assignment 20

## Title

Given a list, split it into two sublists — one for the front half, and one for the back half. If the number of elements is odd, the extra element should go in the front list. So FrontBackSplit() on the list {2, 3, 5, 7, 11} should yield the two lists {2, 3, 5} and {7, 11}. Getting this right for all the cases is harder than it looks. You should check your solution against a few cases (length = 2, length = 3, length=4) to make sure that the list gets split correctly near the shortlist boundary conditions. If it works right for length=4, it probably works right for length=1000. You will probably need special case code to deal with the (length <2) cases.

## Theory

The Front-Back Split problem involves dividing a singly linked list into two halves. The challenge lies in handling various edge cases and ensuring the split is performed correctly for lists of different lengths.

**Key Concepts:**

1. **Two-Pointer Technique (Tortoise and Hare)**: We use two pointers moving at different speeds:
   - `slow` pointer moves one step at a time
   - `fast` pointer moves two steps at a time
   - When `fast` reaches the end, `slow` will be at the midpoint

2. **Handling Odd/Even Lists**:
   - For odd-length lists (e.g., 5 elements): Front gets 3, Back gets 2
   - For even-length lists (e.g., 4 elements): Front gets 2, Back gets 2

3. **Edge Cases**:
   - Empty list (length = 0): Both halves are null
   - Single element (length = 1): Front gets the element, Back is null
   - Two elements (length = 2): Each half gets one element

**Algorithm Steps:**

1. Handle special cases (empty or single-element list)
2. Initialize `slow` at the head and `fast` at the second node
3. Move `fast` two steps and `slow` one step until `fast` reaches the end
4. Split the list at `slow`'s position by breaking the link
5. Assign front and back references appropriately

## **Code**

```cpp
#include <iostream>
using namespace std;

typedef struct Node_sdm {
    int data_sdm;
    struct Node_sdm* next_sdm;
} Node_sdm;


Node_sdm* getNode_sdm(int val_sdm) {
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
    while (temp_sdm->next_sdm)
        temp_sdm = temp_sdm->next_sdm;
    temp_sdm->next_sdm = newNode_sdm;
}


void display_sdm(Node_sdm* head_sdm) {
    Node_sdm* temp_sdm = head_sdm;
    cout << "{ ";
    while (temp_sdm) {
        cout << temp_sdm->data_sdm;
        if (temp_sdm->next_sdm) cout << ", ";
        temp_sdm = temp_sdm->next_sdm;
    }
    cout << " }";
}

void FrontBackSplit_sdm(Node_sdm* source_sdm, Node_sdm*& frontRef_sdm, Node_sdm*& backRef_sdm) {
    if (source_sdm == nullptr) {  
        frontRef_sdm = nullptr;
        backRef_sdm = nullptr;
        return;
    }

    if (source_sdm->next_sdm == nullptr) {  
        frontRef_sdm = source_sdm;
        backRef_sdm = nullptr;
        return;
    }

    Node_sdm* slow_sdm = source_sdm;
    Node_sdm* fast_sdm = source_sdm->next_sdm;

    
    while (fast_sdm != nullptr) {
        fast_sdm = fast_sdm->next_sdm;
        if (fast_sdm != nullptr) {
            slow_sdm = slow_sdm->next_sdm;
            fast_sdm = fast_sdm->next_sdm;
        }
    }

   
    frontRef_sdm = source_sdm;
    backRef_sdm = slow_sdm->next_sdm;
    slow_sdm->next_sdm = nullptr; 
}

int main() {
    Node_sdm* head_sdm = nullptr;
    int n_sdm, val_sdm;

    cout << "Enter number of elements: ";
    cin >> n_sdm;

    cout << "Enter " << n_sdm << " elements:\n";
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
        cin >> val_sdm;
        insertEnd_sdm(head_sdm, val_sdm);
    }

    cout << "\nOriginal List: ";
    display_sdm(head_sdm);

    Node_sdm* front_sdm = nullptr;
    Node_sdm* back_sdm = nullptr;

    FrontBackSplit_sdm(head_sdm, front_sdm, back_sdm);

    cout << "\n\nFront Half: ";
    display_sdm(front_sdm);
    cout << "\nBack Half: ";
    display_sdm(back_sdm);
    cout << endl;

    return 0;
}
```
## Output
![alt text](image-1.png)
## **Conclusion**

The Front-Back Split algorithm efficiently divides a linked list into two halves using the two-pointer technique with O(n) time complexity and O(1) space complexity. 