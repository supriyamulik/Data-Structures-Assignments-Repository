#include <iostream>
using namespace std;

// -------------------- Structure Definition --------------------
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// -------------------- Helper Functions --------------------

// Create a new node
Node* getNode(int val) {
    Node* newNode = new Node;
    newNode->data = val;
    newNode->next = nullptr;
    return newNode;
}

// Insert node at end
void insertEnd(Node*& head, int val) {
    Node* newNode = getNode(val);
    if (!head) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
}

// Display the linked list
void display(Node* head) {
    Node* temp = head;
    cout << "{ ";
    while (temp) {
        cout << temp->data;
        if (temp->next) cout << ", ";
        temp = temp->next;
    }
    cout << " }";
}

// -------------------- FrontBackSplit Function --------------------
void FrontBackSplit(Node* source, Node*& frontRef, Node*& backRef) {
    if (source == nullptr) {  // empty list
        frontRef = nullptr;
        backRef = nullptr;
        return;
    }

    if (source->next == nullptr) {  // only one element
        frontRef = source;
        backRef = nullptr;
        return;
    }

    Node* slow = source;
    Node* fast = source->next;

    // Move 'fast' 2 steps and 'slow' 1 step
    while (fast != nullptr) {
        fast = fast->next;
        if (fast != nullptr) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    // 'slow' is at midpoint
    frontRef = source;
    backRef = slow->next;
    slow->next = nullptr; // break the link
}

// -------------------- Main Function --------------------
int main() {
    Node* head = nullptr;
    int n, val;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        insertEnd(head, val);
    }

    cout << "\nOriginal List: ";
    display(head);

    Node* front = nullptr;
    Node* back = nullptr;

    FrontBackSplit(head, front, back);

    cout << "\n\nFront Half: ";
    display(front);
    cout << "\nBack Half: ";
    display(back);
    cout << endl;

    return 0;
}
