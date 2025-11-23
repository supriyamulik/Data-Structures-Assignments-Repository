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