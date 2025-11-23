# **Assignment 30**

## **Title**

In a call center, customer calls are handled on a first-come, first-served basis. Implement a queue system using Linked list where:
- Each customer call is enqueued as it arrives
- Customer service agents dequeue calls to assist customers
- If there are no calls, the system waits

## **Theory**

A call center queue system implements the FIFO (First-In-First-Out) principle using a linked list structure to manage incoming customer calls efficiently. The dynamic nature of linked lists allows unlimited calls to be queued while maintaining optimal performance for call routing operations.

**Key Concepts:**

1. **Queue Operations**:
   - **Enqueue Call**: Add incoming call to the rear of the queue
   - **Dequeue Call**: Assign next call from front to available agent
   - **Display Calls**: View all waiting calls in the queue
   - **Wait State**: System handles empty queue gracefully

2. **Linked List Structure**:
   - Each node contains call information (ID, customer name) and pointer to next
   - Front pointer tracks the first call in queue
   - Rear pointer tracks the last call in queue
   - Dynamic memory allocation allows unlimited queue growth

3. **FIFO Behavior**:
   - First call received is first call answered
   - New calls always join at the rear
   - Agents always handle calls from the front
   - Ensures fair service to all customers

4. **Wait State Handling**:
   - When queue is empty, system displays waiting message
   - No calls are lost or skipped
   - System ready to accept new calls immediately

**Algorithm Steps:**

**Enqueue Call (Add Call):**
1. Create new node with call details
2. If queue empty, set front and rear to new node
3. Otherwise, link rear's next to new node and update rear
4. Display call received confirmation

**Dequeue Call (Assign to Agent):**
1. Check if queue is empty
2. If empty, display "No calls waiting" message
3. If not empty, retrieve front call information
4. Move front pointer to next call
5. If queue becomes empty, set rear to nullptr
6. Delete dequeued node and display call details

**Display Waiting Calls:**
1. Check if queue is empty
2. Traverse from front to rear
3. Display all calls with position in queue

## **Code**

```cpp
#include <iostream>
#include <string>
using namespace std;

struct Call_sdm {
    int callID_sdm;
    string customerName_sdm;
    Call_sdm* next_sdm;
};

class CallCenterQueue_sdm {
private:
    Call_sdm* front_sdm;
    Call_sdm* rear_sdm;

public:
    CallCenterQueue_sdm() {
        front_sdm = nullptr;
        rear_sdm = nullptr;
    }

    ~CallCenterQueue_sdm() {
        while (front_sdm != nullptr) {
            Call_sdm* temp_sdm = front_sdm;
            front_sdm = front_sdm->next_sdm;
            delete temp_sdm;
        }
    }

    bool isEmpty_sdm() {
        return front_sdm == nullptr;
    }

    void enqueueCall_sdm(int callID_sdm, string customerName_sdm) {
        Call_sdm* newCall_sdm = new Call_sdm();
        newCall_sdm->callID_sdm = callID_sdm;
        newCall_sdm->customerName_sdm = customerName_sdm;
        newCall_sdm->next_sdm = nullptr;

        if (isEmpty_sdm()) {
            front_sdm = rear_sdm = newCall_sdm;
        } else {
            rear_sdm->next_sdm = newCall_sdm;
            rear_sdm = newCall_sdm;
        }

        cout << "\nCall received from " << customerName_sdm 
             << " (Call ID: " << callID_sdm << ")" << endl;
    }

    void dequeueCall_sdm() {
        if (isEmpty_sdm()) {
            cout << "\nNo calls waiting. System is ready for new calls." << endl;
            return;
        }

        Call_sdm* temp_sdm = front_sdm;
        cout << "\n--- Assigning Call to Agent ---" << endl;
        cout << "Call ID: " << temp_sdm->callID_sdm << endl;
        cout << "Customer: " << temp_sdm->customerName_sdm << endl;
        cout << "Call connected to agent!" << endl;

        front_sdm = front_sdm->next_sdm;

        if (front_sdm == nullptr) {
            rear_sdm = nullptr;
        }

        delete temp_sdm;
    }

    void displayCalls_sdm() {
        if (isEmpty_sdm()) {
            cout << "\nNo calls waiting in queue." << endl;
            return;
        }

        cout << "\n--- Waiting Calls ---" << endl;
        Call_sdm* temp_sdm = front_sdm;
        int position_sdm = 1;

        while (temp_sdm != nullptr) {
            cout << position_sdm << ". Call ID: " << temp_sdm->callID_sdm 
                 << " | Customer: " << temp_sdm->customerName_sdm << endl;
            temp_sdm = temp_sdm->next_sdm;
            position_sdm++;
        }
        cout << "---------------------" << endl;
    }
};

int main() {
    CallCenterQueue_sdm queue_sdm;
    int choice_sdm, callID_sdm;
    string customerName_sdm;

    while (true) {
        cout << "\n--- Menu ---" << endl;
        cout << "1. Receive Incoming Call (Enqueue)" << endl;
        cout << "2. Assign Call to Agent (Dequeue)" << endl;
        cout << "3. Display Waiting Calls" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                cout << "\nEnter Call ID: ";
                cin >> callID_sdm;
                cout << "Enter Customer Name: ";
                cin.ignore();
                getline(cin, customerName_sdm);
                queue_sdm.enqueueCall_sdm(callID_sdm, customerName_sdm);
                break;

            case 2:
                queue_sdm.dequeueCall_sdm();
                break;

            case 3:
                queue_sdm.displayCalls_sdm();
                break;

            case 4:
                cout << "\nShutting down call center system. Thank you!" << endl;
                return 0;

            default:
                cout << "\nInvalid choice! Please try again." << endl;
        }
    }

    return 0;
}
```
## **Output**
![alt text](image.png)
## **Conclusion**

The call center queue system efficiently implements FIFO-based call routing using linked list data structure with O(1) time complexity for both enqueue and dequeue operations ensuring instant call handling without performance degradation. The dynamic memory allocation eliminates capacity constraints allowing the system to handle call volume spikes during peak hours while the wait state handling ensures graceful operation when no calls are pending. 