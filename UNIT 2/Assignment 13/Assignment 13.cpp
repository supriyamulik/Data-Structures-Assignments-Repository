#include <iostream>
using namespace std;

struct Appointment {
    int startTime;  
    int endTime;    
    Appointment* next;
};

// Convert minutes to HH:MM
string timeToStr(int time) {
    int h = time / 60;
    int m = time % 60;
    char buffer[6];
    sprintf(buffer, "%02d:%02d", h, m);
    return buffer;
}

Appointment* getNode(int start, int end) {
    Appointment* newNode = new Appointment;
    newNode->startTime = start;
    newNode->endTime = end;
    newNode->next = nullptr;
    return newNode;
}

void freeNode(Appointment* node) {
    delete node;
}

void displayList(Appointment* head) {
    if (!head) { cout << "No appointments.\n"; return; }
    Appointment* temp = head;
    while (temp) {
        cout << timeToStr(temp->startTime) << " - " << timeToStr(temp->endTime) << "\n";
        temp = temp->next;
    }
}

void bookAppointment(Appointment*& head, int start, int end) {
    Appointment* newNode = getNode(start, end);
    if (!head) {
        head = newNode;
    } else {
        Appointment* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
    }
    cout << "Booked: " << timeToStr(start) << " - " << timeToStr(end) << "\n";
}

void cancelAppointment(Appointment*& head, int start, int end) {
    Appointment* temp = head;
    Appointment* prev = nullptr;
    while (temp) {
        if (temp->startTime == start && temp->endTime == end) {
            if (prev) prev->next = temp->next;
            else head = temp->next;
            freeNode(temp);
            cout << "Canceled successfully.\n";
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    cout << "No matching appointment.\n";
}

void sortListData(Appointment* head) {
    for (Appointment* i = head; i != nullptr; i = i->next) {
        for (Appointment* j = i->next; j != nullptr; j = j->next) {
            if (i->startTime > j->startTime) {
                swap(i->startTime, j->startTime);
                swap(i->endTime, j->endTime);
            }
        }
    }
}

void sortListPointer(Appointment*& head) {
    Appointment* sorted = nullptr;
    while (head) {
        Appointment* current = head;
        head = head->next;
        if (!sorted || current->startTime < sorted->startTime) {
            current->next = sorted;
            sorted = current;
        } else {
            Appointment* temp = sorted;
            while (temp->next && temp->next->startTime < current->startTime)
                temp = temp->next;
            current->next = temp->next;
            temp->next = current;
        }
    }
    head = sorted;
}

int main() {
    Appointment* schedule = nullptr;
    int choice;

    do {
        cout << "\n1. Display\n2. Book\n3. Cancel\n4. Sort (data swap)\n5. Sort (pointer)\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayList(schedule);
                break;
            case 2: {
                int sh, sm, eh, em;
                cout << "Start (HH MM): "; cin >> sh >> sm;
                cout << "End (HH MM): "; cin >> eh >> em;
                bookAppointment(schedule, sh*60 + sm, eh*60 + em);
                break;
            }
            case 3: {
                int sh, sm, eh, em;
                cout << "Start (HH MM): "; cin >> sh >> sm;
                cout << "End (HH MM): "; cin >> eh >> em;
                cancelAppointment(schedule, sh*60 + sm, eh*60 + em);
                break;
            }
            case 4:
                sortListData(schedule);
                cout << "Sorted by data swap.\n";
                break;
            case 5:
                sortListPointer(schedule);
                cout << "Sorted by pointer manipulation.\n";
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
