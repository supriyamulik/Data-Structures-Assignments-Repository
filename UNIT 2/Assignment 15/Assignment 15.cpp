#include <iostream>
using namespace std;

// Node structure for doubly linked list
struct Node {
    int data;
    Node* prev;
    Node* next;
};

// Function to insert a bit at the end
void insertEnd(Node*& head, int data) {
    Node* newNode = new Node{data, nullptr, nullptr};
    if (!head) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

// Function to display the binary number
void display(Node* head) {
    while (head) {
        cout << head->data;
        head = head->next;
    }
    cout << endl;
}

// Function to create a copy of a linked list
Node* copyList(Node* head) {
    Node* newHead = nullptr;
    while (head) {
        insertEnd(newHead, head->data);
        head = head->next;
    }
    return newHead;
}

// Function to calculate 1's complement
void onesComplement(Node* head) {
    while (head) {
        head->data = (head->data == 0) ? 1 : 0;
        head = head->next;
    }
}

// Function to calculate 2's complement
void twosComplement(Node*& head) {
    onesComplement(head);

    Node* temp = head;
    while (temp->next)
        temp = temp->next;  // move to last node

    int carry = 1;
    while (temp && carry) {
        int sum = temp->data + carry;
        temp->data = sum % 2;
        carry = sum / 2;
        temp = temp->prev;
    }

    // If carry still remains, add a new bit at the beginning
    if (carry) {
        Node* newNode = new Node{1, nullptr, head};
        head->prev = newNode;
        head = newNode;
    }
}

// Function to add two binary numbers
Node* addBinary(Node* h1, Node* h2) {
    // Move to last nodes
    Node* t1 = h1;
    Node* t2 = h2;
    while (t1->next) t1 = t1->next;
    while (t2->next) t2 = t2->next;

    Node* result = nullptr;
    int carry = 0;

    while (t1 || t2 || carry) {
        int sum = carry;
        if (t1) { sum += t1->data; t1 = t1->prev; }
        if (t2) { sum += t2->data; t2 = t2->prev; }

        insertEnd(result, sum % 2);
        carry = sum / 2;
    }

    // Reverse the result
    Node* prev = nullptr;
    Node* curr = result;
    Node* next = nullptr;
    while (curr) {
        next = curr->next;
        curr->next = prev;
        curr->prev = next;
        prev = curr;
        curr = next;
    }
    result = prev;
    return result;
}

int main() {
    Node* num1 = nullptr;
    Node* num2 = nullptr;

    string bin1, bin2;
    cout << "Enter first binary number: ";
    cin >> bin1;
    cout << "Enter second binary number: ";
    cin >> bin2;

    for (char c : bin1) insertEnd(num1, c - '0');
    for (char c : bin2) insertEnd(num2, c - '0');

    cout << "\nStored Binary Number 1: ";
    display(num1);

    Node* ones = copyList(num1);
    Node* twos = copyList(num1);

    onesComplement(ones);
    cout << "1's Complement: ";
    display(ones);

    twosComplement(twos);
    cout << "2's Complement: ";
    display(twos);

    cout << "\nBinary Addition Result: ";
    Node* sum = addBinary(num1, num2);
    display(sum);

    return 0;
}
