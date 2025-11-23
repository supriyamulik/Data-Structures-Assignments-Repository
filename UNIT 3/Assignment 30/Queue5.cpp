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