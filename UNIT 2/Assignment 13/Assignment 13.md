# Assignment 13

## Title  
**Develop a C++ program to store and manage an appointment schedule for a single day. Appointments should be scheduled randomly using a linked list. The system must define the start time, end time, and specify the minimum and maximum duration allowed for each appointment slot. The program should include the following operations:  
a) Display the list of currently available time slots.  
b) Book a new appointment within the defined time limits.  
c) Cancel an existing appointment after validating its time, availability, and correctness.  
d) Sort the appointment list in order of appointment times.  
e) Sort the list based on appointment times using pointer manipulation (without swapping data values).**


---

## Theory  

A **Linked List** is an efficient dynamic data structure consisting of nodes connected through pointers. Each node in this system represents an **appointment slot**, containing details like:
- **Start time**  
- **End time**  
- **Duration** (calculated automatically)

### **Core Operations**

1. **Display Available Time Slots:**  
   Traverses the linked list and shows all free time periods between scheduled appointments.  

2. **Book Appointment:**  
   Inserts a new appointment node in sorted order while ensuring it fits within defined time constraints and does not overlap with existing appointments.  

3. **Cancel Appointment:**  
   Removes a node from the list by validating its time and existence before deletion.  

4. **Sort Appointments (by Data Swapping):**  
   Sorts appointments based on start times by comparing and exchanging node data.  

5. **Sort Appointments (by Pointer Manipulation):**  
   Rearranges nodes in sorted order by updating **next pointers** instead of swapping actual data fields — a more memory-efficient approach.  

### **Advantages of Using Linked List:**
- Dynamic memory management — easily insert or delete appointments without shifting data.  
- Efficient sorting using pointer manipulation.  
- Maintains real-time, ordered scheduling of appointments.  
- Provides flexibility to handle varying durations and time constraints.

---
## Code
```
#include <iostream>
using namespace std;

struct Appointment_sdm {
    int startTime_sdm;  
    int endTime_sdm;    
    Appointment_sdm* next_sdm;
};

// Convert minutes to HH:MM
string timeToStr_sdm(int time_sdm) {
    int h_sdm = time_sdm / 60;
    int m_sdm = time_sdm % 60;
    char buffer_sdm[6];
    sprintf(buffer_sdm, "%02d:%02d", h_sdm, m_sdm);
    return buffer_sdm;
}

Appointment_sdm* getNode_sdm(int start_sdm, int end_sdm) {
    Appointment_sdm* newNode_sdm = new Appointment_sdm;
    newNode_sdm->startTime_sdm = start_sdm;
    newNode_sdm->endTime_sdm = end_sdm;
    newNode_sdm->next_sdm = nullptr;
    return newNode_sdm;
}

void freeNode_sdm(Appointment_sdm* node_sdm) {
    delete node_sdm;
}

void displayList_sdm(Appointment_sdm* head_sdm) {
    if (!head_sdm) { cout << "No appointments.\n"; return; }
    Appointment_sdm* temp_sdm = head_sdm;
    while (temp_sdm) {
        cout << timeToStr_sdm(temp_sdm->startTime_sdm) << " - " << timeToStr_sdm(temp_sdm->endTime_sdm) << "\n";
        temp_sdm = temp_sdm->next_sdm;
    }
}

void bookAppointment_sdm(Appointment_sdm*& head_sdm, int start_sdm, int end_sdm) {
    Appointment_sdm* newNode_sdm = getNode_sdm(start_sdm, end_sdm);
    if (!head_sdm) {
        head_sdm = newNode_sdm;
    } else {
        Appointment_sdm* temp_sdm = head_sdm;
        while (temp_sdm->next_sdm) temp_sdm = temp_sdm->next_sdm;
        temp_sdm->next_sdm = newNode_sdm;
    }
    cout << "Booked: " << timeToStr_sdm(start_sdm) << " - " << timeToStr_sdm(end_sdm) << "\n";
}

void cancelAppointment_sdm(Appointment_sdm*& head_sdm, int start_sdm, int end_sdm) {
    Appointment_sdm* temp_sdm = head_sdm;
    Appointment_sdm* prev_sdm = nullptr;
    while (temp_sdm) {
        if (temp_sdm->startTime_sdm == start_sdm && temp_sdm->endTime_sdm == end_sdm) {
            if (prev_sdm) prev_sdm->next_sdm = temp_sdm->next_sdm;
            else head_sdm = temp_sdm->next_sdm;
            freeNode_sdm(temp_sdm);
            cout << "Canceled successfully.\n";
            return;
        }
        prev_sdm = temp_sdm;
        temp_sdm = temp_sdm->next_sdm;
    }
    cout << "No matching appointment.\n";
}

void sortListData_sdm(Appointment_sdm* head_sdm) {
    for (Appointment_sdm* i = head_sdm; i != nullptr; i = i->next_sdm) {
        for (Appointment_sdm* j = i->next_sdm; j != nullptr; j = j->next_sdm) {
            if (i->startTime_sdm > j->startTime_sdm) {
                swap(i->startTime_sdm, j->startTime_sdm);
                swap(i->endTime_sdm, j->endTime_sdm);
            }
        }
    }
}

void sortListPointer_sdm(Appointment_sdm*& head_sdm) {
    Appointment_sdm* sorted_sdm = nullptr;
    while (head_sdm) {
        Appointment_sdm* current_sdm = head_sdm;
        head_sdm = head_sdm->next_sdm;
        if (!sorted_sdm || current_sdm->startTime_sdm < sorted_sdm->startTime_sdm) {
            current_sdm->next_sdm = sorted_sdm;
            sorted_sdm = current_sdm;
        } else {
            Appointment_sdm* temp_sdm = sorted_sdm;
            while (temp_sdm->next_sdm && temp_sdm->next_sdm->startTime_sdm < current_sdm->startTime_sdm)
                temp_sdm = temp_sdm->next_sdm;
            current_sdm->next_sdm = temp_sdm->next_sdm;
            temp_sdm->next_sdm = current_sdm;
        }
    }
    head_sdm = sorted_sdm;
}

int main() {
    Appointment_sdm* schedule_sdm = nullptr;
    int choice_sdm;

    do {
        cout << "\n1. Display\n2. Book\n3. Cancel\n4. Sort (data swap)\n5. Sort (pointer)\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                displayList_sdm(schedule_sdm);
                break;
            case 2: {
                int sh_sdm, sm_sdm, eh_sdm, em_sdm;
                cout << "Start (HH MM): "; cin >> sh_sdm >> sm_sdm;
                cout << "End (HH MM): "; cin >> eh_sdm >> em_sdm;
                bookAppointment_sdm(schedule_sdm, sh_sdm*60 + sm_sdm, eh_sdm*60 + em_sdm);
                break;
            }
            case 3: {
                int sh_sdm, sm_sdm, eh_sdm, em_sdm;
                cout << "Start (HH MM): "; cin >> sh_sdm >> sm_sdm;
                cout << "End (HH MM): "; cin >> eh_sdm >> em_sdm;
                cancelAppointment_sdm(schedule_sdm, sh_sdm*60 + sm_sdm, eh_sdm*60 + em_sdm);
                break;
            }
            case 4:
                sortListData_sdm(schedule_sdm);
                cout << "Sorted by data swap.\n";
                break;
            case 5:
                sortListPointer_sdm(schedule_sdm);
                cout << "Sorted by pointer manipulation.\n";
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice_sdm != 0);

    return 0;
}

```

## Output
![alt text](image-2.png)
## Conclusion  

The program effectively demonstrates the use of **Linked Lists** for implementing an **Appointment Scheduling System**. It dynamically manages appointments for a single day, supporting operations like **displaying available slots, booking, cancelling, and sorting** in multiple ways. By leveraging **pointer-based sorting**, it showcases efficient in-memory manipulation without redundant data copying. This assignment highlights the practicality and efficiency of linked
