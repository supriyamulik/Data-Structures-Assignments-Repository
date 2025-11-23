# **Assignment 28**

## **Title**

Write a program that maintains a queue of passengers waiting to see a ticket agent. The program user should be able to insert a new passenger at the rear of the queue, Display the passenger at the front of the Queue, or remove the passenger at the front of the queue. The program will display the number of passengers left in the queue just before it terminates.

## **Theory**

A passenger queue system implements the FIFO (First-In-First-Out) principle using a linked list structure to manage passengers waiting to see a ticket agent. The dynamic nature of linked lists allows unlimited passengers to join the queue while maintaining efficient insertion and removal operations.

**Key Concepts:**

1. **Queue Operations**:
   - **Insert**: Add passenger at the rear of the queue
   - **Display Front**: View passenger details at the front without removing
   - **Remove**: Dequeue the passenger at the front
   - **Count**: Track the total number of passengers in queue

2. **Linked List Structure**:
   - Each node contains passenger information and pointer to next
   - Front pointer tracks the first passenger in line
   - Rear pointer tracks the last passenger in line
   - Counter variable maintains queue size

3. **FIFO Behavior**:
   - New passengers always join at the rear
   - Ticket agent always serves from the front
   - Maintains fair ordering of service

**Algorithm Steps:**

**Insert Passenger:**
1. Create new node with passenger details
2. If queue empty, set front and rear to new node
3. Otherwise, link rear's next to new node and update rear
4. Increment passenger count

**Display Front Passenger:**
1. Check if queue is empty
2. If not empty, display front passenger information
3. Do not remove or modify the queue

**Remove Passenger:**
1. Check if queue is empty
2. Store front passenger information
3. Move front pointer to next passenger
4. If queue becomes empty, set rear to nullptr
5. Delete removed node and decrement count

## **Code**

```cpp
#include <iostream>
#include <string>
using namespace std;

struct Passenger_sdm {
    int id_sdm;
    string name_sdm;
    Passenger_sdm* next_sdm;
};

class PassengerQueue_sdm {
private:
    Passenger_sdm* front_sdm;
    Passenger_sdm* rear_sdm;
    int count_sdm;

public:
    PassengerQueue_sdm() {
        front_sdm = nullptr;
        rear_sdm = nullptr;
        count_sdm = 0;
    }

    ~PassengerQueue_sdm() {
        while (front_sdm != nullptr) {
            Passenger_sdm* temp_sdm = front_sdm;
            front_sdm = front_sdm->next_sdm;
            delete temp_sdm;
        }
    }

    bool isEmpty_sdm() {
        return front_sdm == nullptr;
    }

    void insertPassenger_sdm(int id_sdm, string name_sdm) {
        Passenger_sdm* newPassenger_sdm = new Passenger_sdm();
        newPassenger_sdm->id_sdm = id_sdm;
        newPassenger_sdm->name_sdm = name_sdm;
        newPassenger_sdm->next_sdm = nullptr;

        if (isEmpty_sdm()) {
            front_sdm = rear_sdm = newPassenger_sdm;
        } else {
            rear_sdm->next_sdm = newPassenger_sdm;
            rear_sdm = newPassenger_sdm;
        }

        count_sdm++;
        cout << "\nPassenger " << name_sdm << " (ID: " << id_sdm 
             << ") added to the queue!" << endl;
    }

    void displayFront_sdm() {
        if (isEmpty_sdm()) {
            cout << "\nNo passengers in the queue!" << endl;
            return;
        }

        cout << "\n--- Front Passenger ---" << endl;
        cout << "ID: " << front_sdm->id_sdm << endl;
        cout << "Name: " << front_sdm->name_sdm << endl;
        cout << "-----------------------" << endl;
    }

    void removePassenger_sdm() {
        if (isEmpty_sdm()) {
            cout << "\nNo passengers to remove!" << endl;
            return;
        }

        Passenger_sdm* temp_sdm = front_sdm;
        cout << "\nPassenger " << temp_sdm->name_sdm << " (ID: " 
             << temp_sdm->id_sdm << ") has been served!" << endl;

        front_sdm = front_sdm->next_sdm;

        if (front_sdm == nullptr) {
            rear_sdm = nullptr;
        }

        delete temp_sdm;
        count_sdm--;
    }

    int getCount_sdm() {
        return count_sdm;
    }
};

int main() {
    PassengerQueue_sdm queue_sdm;
    int choice_sdm, id_sdm;
    string name_sdm;



    while (true) {
        cout << "\n--- Menu ---" << endl;
        cout << "1. Insert Passenger at Rear" << endl;
        cout << "2. Display Front Passenger" << endl;
        cout << "3. Remove Front Passenger" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                cout << "\nEnter Passenger ID: ";
                cin >> id_sdm;
                cout << "Enter Passenger Name: ";
                cin.ignore();
                getline(cin, name_sdm);
                queue_sdm.insertPassenger_sdm(id_sdm, name_sdm);
                break;

            case 2:
                queue_sdm.displayFront_sdm();
                break;

            case 3:
                queue_sdm.removePassenger_sdm();
                break;

            case 4:
                cout << "\n========================================" << endl;
                cout << "Total passengers left in queue: " << queue_sdm.getCount_sdm() << endl;
                cout << "Thank you for using the system!" << endl;
                cout << "========================================" << endl;
                return 0;

            default:
                cout << "\nInvalid choice! Please try again." << endl;
        }
    }

    return 0;
}
```
## **Output**
![alt text](image-2.png)
## **Conclusion**

The ticket agent passenger queue system effectively implements a FIFO-based service mechanism using linked list data structure, providing O(1) time complexity for insertion at rear and removal from front operations while maintaining dynamic memory allocation for unlimited passenger capacity.