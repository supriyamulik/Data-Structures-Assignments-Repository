# **Assignment 26**

## **Title**

Write a program to keep track of patients as they checked into a medical clinic, assigning patients to doctors on a first-come, first-served basis.

## **Theory**

A queue is a linear data structure that follows the First-In-First-Out (FIFO) principle, making it ideal for managing patient check-ins at a medical clinic. Using a linked list implementation provides dynamic memory allocation, allowing the queue to grow and shrink as patients arrive and are assigned to doctors.

**Key Concepts:**

1. **Queue Operations**:
   - **Enqueue**: Add a patient to the rear of the queue
   - **Dequeue**: Remove and assign the patient from the front of the queue
   - **Display**: View all patients currently waiting
   - **isEmpty**: Check if there are any patients waiting

2. **FIFO Principle**:
   - First patient to arrive is the first to see the doctor
   - New patients are added at the rear (end) of the queue
   - Patients are called from the front (beginning) of the queue

3. **Linked List Implementation**:
   - Each node contains patient information and a pointer to the next patient
   - Front pointer points to the first patient in line
   - Rear pointer points to the last patient in line
   - Dynamic size allows unlimited patient queue

**Algorithm Steps:**

**Enqueue Operation (Add Patient):**
1. Create a new node with patient information
2. If queue is empty, set both front and rear to new node
3. Otherwise, link rear's next to new node and update rear
4. Display confirmation message

**Dequeue Operation (Assign to Doctor):**
1. Check if queue is empty
2. If empty, display "No patients waiting" message
3. If not empty, retrieve front patient's information
4. Move front pointer to next patient
5. If queue becomes empty, set rear to nullptr
6. Delete the dequeued node and display patient info

**Display Operation:**
1. Check if queue is empty
2. Traverse from front to rear
3. Display each patient's information

## **Code**

```cpp
#include <iostream>
#include <string>
using namespace std;

// Node structure for patient
struct Patient_sdm {
    int id_sdm;
    string name_sdm;
    Patient_sdm* next_sdm;
};

// Queue class using linked list
class PatientQueue_sdm {
private:
    Patient_sdm* front_sdm;
    Patient_sdm* rear_sdm;

public:
    // Constructor
    PatientQueue_sdm() {
        front_sdm = nullptr;
        rear_sdm = nullptr;
    }

    // Check if queue is empty
    bool isEmpty_sdm() {
        return front_sdm == nullptr;
    }

    // Add patient to queue (Enqueue)
    void enqueue_sdm(int id_sdm, string name_sdm) {
        Patient_sdm* newPatient_sdm = new Patient_sdm();
        newPatient_sdm->id_sdm = id_sdm;
        newPatient_sdm->name_sdm = name_sdm;
        newPatient_sdm->next_sdm = nullptr;

        if (isEmpty_sdm()) {
            front_sdm = rear_sdm = newPatient_sdm;
        } else {
            rear_sdm->next_sdm = newPatient_sdm;
            rear_sdm = newPatient_sdm;
        }

        cout << "\nPatient " << name_sdm << " (ID: " << id_sdm 
             << ") checked in successfully!" << endl;
    }

    // Remove patient from queue and assign to doctor (Dequeue)
    void dequeue_sdm() {
        if (isEmpty_sdm()) {
            cout << "\nNo patients waiting in the queue!" << endl;
            return;
        }

        Patient_sdm* temp_sdm = front_sdm;
        cout << "\nAssigning Patient to Doctor:" << endl;
        cout << "  ID: " << temp_sdm->id_sdm << endl;
        cout << "  Name: " << temp_sdm->name_sdm << endl;

        front_sdm = front_sdm->next_sdm;

        if (front_sdm == nullptr) {
            rear_sdm = nullptr;
        }

        delete temp_sdm;
        cout << "Patient has been assigned to the doctor." << endl;
    }

    // Display all patients in queue
    void display_sdm() {
        if (isEmpty_sdm()) {
            cout << "\nNo patients waiting in the queue!" << endl;
            return;
        }

        cout << "\n--- Patients Waiting in Queue ---" << endl;
        Patient_sdm* temp_sdm = front_sdm;
        int position_sdm = 1;

        while (temp_sdm != nullptr) {
            cout << position_sdm << ". ID: " << temp_sdm->id_sdm 
                 << " | Name: " << temp_sdm->name_sdm << endl;
            temp_sdm = temp_sdm->next_sdm;
            position_sdm++;
        }
        cout << "----------------------------------" << endl;
    }

    // Destructor
    ~PatientQueue_sdm() {
        while (!isEmpty_sdm()) {
            Patient_sdm* temp_sdm = front_sdm;
            front_sdm = front_sdm->next_sdm;
            delete temp_sdm;
        }
    }
};

int main() {
    PatientQueue_sdm queue_sdm;
    int choice_sdm, id_sdm;
    string name_sdm;


    while (true) {
        cout << "\n--- Menu ---" << endl;
        cout << "1. Check-in Patient (Enqueue)" << endl;
        cout << "2. Assign Patient to Doctor (Dequeue)" << endl;
        cout << "3. Display Waiting Patients" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                cout << "\nEnter Patient ID: ";
                cin >> id_sdm;
                cout << "Enter Patient Name: ";
                cin.ignore();
                getline(cin, name_sdm);
                queue_sdm.enqueue_sdm(id_sdm, name_sdm);
                break;

            case 2:
                queue_sdm.dequeue_sdm();
                break;

            case 3:
                queue_sdm.display_sdm();
                break;

            case 4:
                cout << "\nExiting system. Thank you!" << endl;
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

The patient queue management system successfully demonstrates the practical application of queue data structure in real-world scenarios where fairness and order are paramount. This implementation uses a linked list-based queue that provides efficient O(1) time complexity for both enqueue and dequeue operations, ensuring that patient check-ins and doctor assignments happen instantly regardless of queue size. 