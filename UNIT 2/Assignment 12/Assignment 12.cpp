#include <iostream>
using namespace std;

struct Node {
    int seatNo;
    bool booked;     
    Node* next;
    Node* prev;
};

Node* createRow(int n)
{
    Node* head = nullptr;
    Node* temp = nullptr;

    for (int i = 1; i <= n; i++) {
        Node* newNode = new Node;
        newNode->seatNo = i;
        newNode->booked = false;
        newNode->next = nullptr;
        newNode->prev = nullptr;

        if (head == nullptr) 
        {
            head = newNode;
            temp = newNode;
        } 
        else 
        {
            temp->next = newNode;
            newNode->prev = temp;
            temp = newNode;
        }
    }
    temp->next = head;
    head->prev = temp;

    return head;
}

void displaySeats(Node* head) 
{
    if (!head) return;
    Node* temp = head;
    do {
        cout << (temp->booked ? "[X]" : "[O]") << " ";  
        temp = temp->next;
    } while (temp != head);
    cout << endl;
}

void displayMultiplex(Node* rows[], int rowCount) {
    cout << "\n--- Seat Layout ---\n";
    for (int i = 0; i < rowCount; i++) {
        cout << "Row " << (i+1) << ": ";
        displaySeats(rows[i]);
    }
}

void bookSeat(Node* head, int seatNo) {
    if (!head) return;
    Node* temp = head;
    do {
        if (temp->seatNo == seatNo) {
            if (temp->booked) {
                cout << "Seat " << seatNo << " is already booked!\n";
            } else {
                temp->booked = true;
                cout << "Seat " << seatNo << " booked successfully!\n";
            }
            return;
        }
        temp = temp->next;
    } while (temp != head);
    cout << "Invalid seat number!\n";
}

void cancelSeat(Node* head, int seatNo) {
    if (!head) return;
    Node* temp = head;
    do {
        if (temp->seatNo == seatNo) {
            if (!temp->booked) {
                cout << "Seat " << seatNo << " is not booked.\n";
            } else {
                temp->booked = false;
                cout << "Seat " << seatNo << " cancelled successfully!\n";
            }
            return;
        }
        temp = temp->next;
    } while (temp != head);
    cout << "Invalid seat number!\n";
}

void bookMultipleSeats(Node* head, int count) {
    for (int i = 0; i < count; i++) {
        int seatNo;
        cout << "Enter seat number to book: ";
        cin >> seatNo;
        bookSeat(head, seatNo);
    }
}

int main() {
    const int ROWS = 8, SEATS = 8;
    Node* multiplex[ROWS];

    for (int i = 0; i < ROWS; i++) {
        multiplex[i] = createRow(SEATS);
    }

    int choice, row, seat, count;
    do {
        cout << "\n--- Galaxy Multiplex Menu ---\n";
        cout << "1. Display Seats\n2. Book Seat\n3. Book Multiple Seats\n4. Cancel Booking\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayMultiplex(multiplex, ROWS);
                break;
            case 2:
                cout << "Enter row (1-8) and seat (1-8): ";
                cin >> row >> seat;
                if (row >= 1 && row <= ROWS) bookSeat(multiplex[row-1], seat);
                else cout << "Invalid row!\n";
                break;
            case 3:
                cout << "Enter row (1-8) and number of seats: ";
                cin >> row >> count;
                if (row >= 1 && row <= ROWS) bookMultipleSeats(multiplex[row-1], count);
                else cout << "Invalid row!\n";
                break;
            case 4:
                cout << "Enter row (1-8) and seat (1-8): ";
                cin >> row >> seat;
                if (row >= 1 && row <= ROWS) cancelSeat(multiplex[row-1], seat);
                else cout << "Invalid row!\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
