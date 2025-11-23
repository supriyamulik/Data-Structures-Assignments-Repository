# Assignment 12

## Title  
**Implementation of Ticket Reservation System for Galaxy Multiplex Using Doubly Circular Linked List**  

The Galaxy Multiplex has 8 rows, with 8 seats in each row. To manage seat availability dynamically, a **doubly circular linked list** is used for each row. An **array stores head pointers** for each row’s linked list. Initially, some seats are assumed to be **randomly booked**. The system provides a flexible way to **display available seats**, **book seats**, and **cancel bookings** as per customer requests.  

---

## Theory  

A **Doubly Circular Linked List (DCLL)** is a variation of a linked list where:  
1. Each node contains a **data field** (here, seat number or status) and two pointers: **prev** and **next**.  
2. The **last node points back to the first node**, forming a circle, which allows **continuous traversal** from any seat.  

**Application in Ticket Reservation:**  
- Each **row of seats** is represented by a separate DCLL.  
- An **array of head pointers** maintains access to all rows efficiently.  
- **Booking a seat** marks the seat as reserved in the corresponding list.  
- **Cancelling a booking** updates the seat status to available.  
- **Displaying seats** traverses the DCLL for each row and shows availability.  

**Advantages of DCLL for this System:**  
- **Efficient Traversal:** Both forward and backward traversal is possible.  
- **Circular Structure:** Easy to loop through all seats repeatedly.  
- **Dynamic Updates:** Seats can be booked or cancelled without shifting elements, unlike arrays.  
- **Scalable:** Adding or modifying rows is straightforward using the head pointer array.  

---
## Code
```
#include <iostream> 
using namespace std;

struct Node_sdm {
    int seatNo_sdm;
    bool booked_sdm;     
    Node_sdm* next_sdm;
    Node_sdm* prev_sdm;
};

Node_sdm* createRow_sdm(int n_sdm)
{
    Node_sdm* head_sdm = nullptr;
    Node_sdm* temp_sdm = nullptr;

    for (int i_sdm = 1; i_sdm <= n_sdm; i_sdm++) {
        Node_sdm* newNode_sdm = new Node_sdm;
        newNode_sdm->seatNo_sdm = i_sdm;
        newNode_sdm->booked_sdm = false;
        newNode_sdm->next_sdm = nullptr;
        newNode_sdm->prev_sdm = nullptr;

        if (head_sdm == nullptr) 
        {
            head_sdm = newNode_sdm;
            temp_sdm = newNode_sdm;
        } 
        else 
        {
            temp_sdm->next_sdm = newNode_sdm;
            newNode_sdm->prev_sdm = temp_sdm;
            temp_sdm = newNode_sdm;
        }
    }
    temp_sdm->next_sdm = head_sdm;
    head_sdm->prev_sdm = temp_sdm;

    return head_sdm;
}

void displaySeats_sdm(Node_sdm* head_sdm) 
{
    if (!head_sdm) return;
    Node_sdm* temp_sdm = head_sdm;
    do {
        cout << (temp_sdm->booked_sdm ? "[X]" : "[O]") << " ";  
        temp_sdm = temp_sdm->next_sdm;
    } while (temp_sdm != head_sdm);
    cout << endl;
}

void displayMultiplex_sdm(Node_sdm* rows_sdm[], int rowCount_sdm) {
    cout << "\n--- Seat Layout ---\n";
    for (int i_sdm = 0; i_sdm < rowCount_sdm; i_sdm++) {
        cout << "Row " << (i_sdm+1) << ": ";
        displaySeats_sdm(rows_sdm[i_sdm]);
    }
}

void bookSeat_sdm(Node_sdm* head_sdm, int seatNo_sdm) {
    if (!head_sdm) return;
    Node_sdm* temp_sdm = head_sdm;
    do {
        if (temp_sdm->seatNo_sdm == seatNo_sdm) {
            if (temp_sdm->booked_sdm) {
                cout << "Seat " << seatNo_sdm << " is already booked!\n";
            } else {
                temp_sdm->booked_sdm = true;
                cout << "Seat " << seatNo_sdm << " booked successfully!\n";
            }
            return;
        }
        temp_sdm = temp_sdm->next_sdm;
    } while (temp_sdm != head_sdm);
    cout << "Invalid seat number!\n";
}

void cancelSeat_sdm(Node_sdm* head_sdm, int seatNo_sdm) {
    if (!head_sdm) return;
    Node_sdm* temp_sdm = head_sdm;
    do {
        if (temp_sdm->seatNo_sdm == seatNo_sdm) {
            if (!temp_sdm->booked_sdm) {
                cout << "Seat " << seatNo_sdm << " is not booked.\n";
            } else {
                temp_sdm->booked_sdm = false;
                cout << "Seat " << seatNo_sdm << " cancelled successfully!\n";
            }
            return;
        }
        temp_sdm = temp_sdm->next_sdm;
    } while (temp_sdm != head_sdm);
    cout << "Invalid seat number!\n";
}

void bookMultipleSeats_sdm(Node_sdm* head_sdm, int count_sdm) {
    for (int i_sdm = 0; i_sdm < count_sdm; i_sdm++) {
        int seatNo_sdm;
        cout << "Enter seat number to book: ";
        cin >> seatNo_sdm;
        bookSeat_sdm(head_sdm, seatNo_sdm);
    }
}

int main() {
    const int ROWS_sdm = 8, SEATS_sdm = 8;
    Node_sdm* multiplex_sdm[ROWS_sdm];

    for (int i_sdm = 0; i_sdm < ROWS_sdm; i_sdm++) {
        multiplex_sdm[i_sdm] = createRow_sdm(SEATS_sdm);
    }

    int choice_sdm, row_sdm, seat_sdm, count_sdm;
    do {
        cout << "\n--- Galaxy Multiplex Menu ---\n";
        cout << "1. Display Seats\n2. Book Seat\n3. Book Multiple Seats\n4. Cancel Booking\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                displayMultiplex_sdm(multiplex_sdm, ROWS_sdm);
                break;
            case 2:
                cout << "Enter row (1-8) and seat (1-8): ";
                cin >> row_sdm >> seat_sdm;
                if (row_sdm >= 1 && row_sdm <= ROWS_sdm) bookSeat_sdm(multiplex_sdm[row_sdm-1], seat_sdm);
                else cout << "Invalid row!\n";
                break;
            case 3:
                cout << "Enter row (1-8) and number of seats: ";
                cin >> row_sdm >> count_sdm;
                if (row_sdm >= 1 && row_sdm <= ROWS_sdm) bookMultipleSeats_sdm(multiplex_sdm[row_sdm-1], count_sdm);
                else cout << "Invalid row!\n";
                break;
            case 4:
                cout << "Enter row (1-8) and seat (1-8): ";
                cin >> row_sdm >> seat_sdm;
                if (row_sdm >= 1 && row_sdm <= ROWS_sdm) cancelSeat_sdm(multiplex_sdm[row_sdm-1], seat_sdm);
                else cout << "Invalid row!\n";
                break;
        }
    } while (choice_sdm != 0);

    return 0;
}

```

## Output
![This is the Output](image-1.png)
![alt text](image.png)
## Conclusion  

The program implements a **dynamic ticket reservation system** for Galaxy Multiplex using **Doubly Circular Linked Lists**. It allows **real-time booking, cancellation, and display of seats**, demonstrating efficient management of resources in a multiplex setting. Using DCLLs ensures **easy traversal, modification, and maintenance** of seat availability, reflecting a real-world reservation system effectively.  