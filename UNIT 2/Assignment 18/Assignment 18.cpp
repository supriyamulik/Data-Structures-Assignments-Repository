#include <iostream>
using namespace std;

// ------------------------ Structure Definition ------------------------
typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} *DNode;

// ------------------------ Helper Functions ------------------------

// Function to create a new node
DNode createNode(int data) {
    DNode newNode = new Node;
    newNode->data = data;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}

// Function to insert node at end
void insertEnd(DNode &head, int data) {
    DNode newNode = createNode(data);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    DNode temp = head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

// Function to display the list
void display(DNode head) {
    DNode temp = head;
    while (temp) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

// ------------------------ Bubble Sort ------------------------
void bubbleSort(DNode head) {
    if (!head) return;

    bool swapped;
    DNode ptr1;
    DNode lptr = nullptr; // marks the end of the sorted portion

    do {
        swapped = false;
        ptr1 = head;

        while (ptr1->next != lptr) {
            if (ptr1->data > ptr1->next->data) {
                // Swap the data
                int temp = ptr1->data;
                ptr1->data = ptr1->next->data;
                ptr1->next->data = temp;
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1; // move boundary backward
    } while (swapped);
}

// ------------------------ Main Function ------------------------
int main() {
    DNode head = nullptr;
    int n, val;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        insertEnd(head, val);
    }

    cout << "\nDoubly Linked List before sorting:\n";
    display(head);

    bubbleSort(head);

    cout << "\nDoubly Linked List after Bubble Sort:\n";
    display(head);

    return 0;
}
