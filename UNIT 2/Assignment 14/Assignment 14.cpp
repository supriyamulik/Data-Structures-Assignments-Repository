#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* getNode(int val) 
{
    Node* newNode = new Node;
    newNode->data = val;
    newNode->next = nullptr;
    return newNode;
}


void insertEnd(Node*& head, int val) {
    Node* newNode = getNode(val);
    if (!head) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = newNode;
}


void displayList(Node* head) {
    if (!head) {
        cout << "Empty\n";
        return;
    }
    Node* temp = head;
    while (temp) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << "\n";
}

bool exists(Node* head, int val) {
    Node* temp = head;
    while (temp) {
        if (temp->data == val) return true;
        temp = temp->next;
    }
    return false;
}


Node* intersection(Node* A, Node* B) {
    Node* result = nullptr;
    Node* temp = A;
    while (temp) {
        if (exists(B, temp->data))
            insertEnd(result, temp->data);
        temp = temp->next;
    }
    return result;
}


Node* symmetricDifference(Node* A, Node* B) {
    Node* result = nullptr;
    Node* temp = A;
    while (temp) {
        if (!exists(B, temp->data))
            insertEnd(result, temp->data);
        temp = temp->next;
    }
    temp = B;
    while (temp) {
        if (!exists(A, temp->data))
            insertEnd(result, temp->data);
        temp = temp->next;
    }
    return result;
}

// Count students not in A or B (assuming IDs from 1 to n)
int countNeither(Node* A, Node* B, int totalStudents) {
    int count = 0;
    for (int i = 1; i <= totalStudents; i++) {
        if (!exists(A, i) && !exists(B, i))
            count++;
    }
    return count;
}

int main() {
    Node* setA = nullptr; // Cricket lovers
    Node* setB = nullptr; // Football lovers

    int nA, nB, totalStudents;
    cout << "Enter total number of students in class: ";
    cin >> totalStudents;

    cout << "Enter number of students who like Cricket: ";
    cin >> nA;
    cout << "Enter their IDs: ";
    for (int i = 0; i < nA; i++) {
        int id; cin >> id;
        insertEnd(setA, id);
    }

    cout << "Enter number of students who like Football: ";
    cin >> nB;
    cout << "Enter their IDs: ";
    for (int i = 0; i < nB; i++) {
        int id; cin >> id;
        insertEnd(setB, id);
    }

    cout << "\nStudents who like both Cricket and Football: ";
    Node* both = intersection(setA, setB);
    displayList(both);

    cout << "Students who like either Cricket or Football, but not both: ";
    Node* either = symmetricDifference(setA, setB);
    displayList(either);

    int neither = countNeither(setA, setB, totalStudents);
    cout << "Number of students who like neither Cricket nor Football: " << neither << "\n";

    return 0;
}
