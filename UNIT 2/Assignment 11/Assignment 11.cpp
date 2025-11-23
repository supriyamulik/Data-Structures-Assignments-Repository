#include <iostream>
#include <string>
using namespace std;

// Node structure
struct Node {
    int PRN;           
    string name;       
    Node* next;
};

// Function to allocate memory for new node
Node* getNode(int prn, string nm) {
    Node* newNode = new Node;
    newNode->PRN = prn;
    newNode->name = nm;
    newNode->next = nullptr;
    return newNode;
}

// Free a node
void freeNode(Node* p) {
    delete p;
}

// Insert at beginning (President)
void addPresident(Node*& head, int prn, string nm) {
    Node* newNode = getNode(prn, nm);
    newNode->next = head;
    head = newNode;
}

// Insert at end (Secretary)
void addSecretary(Node*& head, int prn, string nm) {
    Node* newNode = getNode(prn, nm);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Insert member after President and before Secretary
void addMember(Node*& head, int prn, string nm) {
    if (head == nullptr) {
        cout << "List empty. First add President and Secretary.\n";
        return;
    }
    Node* temp = head;
    // stop at second last node (before Secretary)
    while (temp->next != nullptr && temp->next->next != nullptr) {
        temp = temp->next;
    }
    Node* newNode = getNode(prn, nm);
    newNode->next = temp->next;
    temp->next = newNode;
}

// Delete member by PRN
void deleteMember(Node*& head, int prn) {
    if (head == nullptr) {
        cout << "List empty.\n";
        return;
    }
    if (head->PRN == prn) { // delete President
        Node* temp = head;
        head = head->next;
        freeNode(temp);
        return;
    }
    Node* curr = head, *prev = nullptr;
    while (curr != nullptr && curr->PRN != prn) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        cout << "Member not found.\n";
        return;
    }
    prev->next = curr->next;
    freeNode(curr);
}

// Count members
int countMembers(Node* head) {
    int cnt = 0;
    while (head != nullptr) {
        cnt++;
        head = head->next;
    }
    return cnt;
}

// Display list
void display(Node* head) {
    if (head == nullptr) {
        cout << "No members.\n";
        return;
    }
    cout << "\nClub Members:\n";
    while (head != nullptr) {
        cout << head->PRN << " - " << head->name << endl;
        head = head->next;
    }
}

// Concatenate two lists
Node* concatenate(Node* head1, Node* head2) {
    if (head1 == nullptr) return head2;
    Node* temp = head1;
    while (temp->next != nullptr) temp = temp->next;
    temp->next = head2;
    return head1;
}

// Reverse linked list
Node* reverseList(Node* head) {
    Node* prev = nullptr, *curr = head, *next = nullptr;
    while (curr != nullptr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

// Search by PRN
Node* search(Node* head, int prn) {
    while (head != nullptr) {
        if (head->PRN == prn) return head;
        head = head->next;
    }
    return nullptr;
}

// Sort list by PRN (simple bubble sort)
void sortList(Node* head) {
    if (head == nullptr) return;
    for (Node* i = head; i->next != nullptr; i = i->next) {
        for (Node* j = i->next; j != nullptr; j = j->next) {
            if (i->PRN > j->PRN) {
                swap(i->PRN, j->PRN);
                swap(i->name, j->name);
            }
        }
    }
}

int main() {
    Node* head = nullptr;
    int choice, prn;
    string name;

    do {
        cout << "\n--- Vertex Club Menu ---\n";
        cout << "1. Add President\n2. Add Secretary\n3. Add Member\n4. Delete Member\n";
        cout << "5. Count Members\n6. Display Members\n7. Concatenate Another List\n";
        cout << "8. Reverse List\n9. Search Member by PRN\n10. Sort by PRN\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter PRN & Name: ";
                cin >> prn >> name;
                addPresident(head, prn, name);
                break;
            case 2:
                cout << "Enter PRN & Name: ";
                cin >> prn >> name;
                addSecretary(head, prn, name);
                break;
            case 3:
                cout << "Enter PRN & Name: ";
                cin >> prn >> name;
                addMember(head, prn, name);
                break;
            case 4:
                cout << "Enter PRN to delete: ";
                cin >> prn;
                deleteMember(head, prn);
                break;
            case 5:
                cout << "Total Members: " << countMembers(head) << endl;
                break;
            case 6:
                display(head);
                break;
            case 7: {
                cout << "Enter members of second division (end with -1):\n";
                Node* head2 = nullptr;
                while (true) {
                    cout << "PRN (-1 to stop): ";
                    cin >> prn;
                    if (prn == -1) break;
                    cout << "Name: ";
                    cin >> name;
                    addSecretary(head2, prn, name);
                }
                head = concatenate(head, head2);
                break;
            }
            case 8:
                head = reverseList(head);
                cout << "List reversed.\n";
                break;
            case 9:
                cout << "Enter PRN to search: ";
                cin >> prn;
                if (search(head, prn)) cout << "Member Found!\n";
                else cout << "Not Found.\n";
                break;
            case 10:
                sortList(head);
                cout << "List sorted by PRN.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
