#include <iostream>
using namespace std;

class MultipleQueue_sdm {
private:
    int* arr_sdm;
    int* front_sdm;
    int* rear_sdm;
    int numQueues_sdm;
    int queueSize_sdm;

public:
    MultipleQueue_sdm(int n_sdm, int size_sdm) {
        numQueues_sdm = n_sdm;
        queueSize_sdm = size_sdm;
        arr_sdm = new int[n_sdm * size_sdm];
        front_sdm = new int[n_sdm];
        rear_sdm = new int[n_sdm];

        for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
            front_sdm[i_sdm] = -1;
            rear_sdm[i_sdm] = -1;
        }
    }

    ~MultipleQueue_sdm() {
        delete[] arr_sdm;
        delete[] front_sdm;
        delete[] rear_sdm;
    }

    bool isFull_sdm(int queueNum_sdm) {
        return rear_sdm[queueNum_sdm] == queueSize_sdm - 1;
    }

    bool isEmpty_sdm(int queueNum_sdm) {
        return front_sdm[queueNum_sdm] == -1 || 
               front_sdm[queueNum_sdm] > rear_sdm[queueNum_sdm];
    }

    void add_sdm(int queueNum_sdm, int value_sdm) {
        if (isFull_sdm(queueNum_sdm)) {
            cout << "\nQueue " << queueNum_sdm + 1 << " Overflow! Cannot add element." << endl;
            return;
        }

        if (front_sdm[queueNum_sdm] == -1) {
            front_sdm[queueNum_sdm] = 0;
        }

        rear_sdm[queueNum_sdm]++;
        int index_sdm = queueNum_sdm * queueSize_sdm + rear_sdm[queueNum_sdm];
        arr_sdm[index_sdm] = value_sdm;

        cout << "\nAdded " << value_sdm << " to Queue " << queueNum_sdm + 1 << endl;
    }

    void deleteElement_sdm(int queueNum_sdm) {
        if (isEmpty_sdm(queueNum_sdm)) {
            cout << "\nQueue " << queueNum_sdm + 1 << " Underflow! No elements to delete." << endl;
            return;
        }

        int index_sdm = queueNum_sdm * queueSize_sdm + front_sdm[queueNum_sdm];
        int deleted_sdm = arr_sdm[index_sdm];

        front_sdm[queueNum_sdm]++;

        if (front_sdm[queueNum_sdm] > rear_sdm[queueNum_sdm]) {
            front_sdm[queueNum_sdm] = -1;
            rear_sdm[queueNum_sdm] = -1;
        }

        cout << "\nDeleted " << deleted_sdm << " from Queue " << queueNum_sdm + 1 << endl;
    }

    void display_sdm(int queueNum_sdm) {
        if (isEmpty_sdm(queueNum_sdm)) {
            cout << "\nQueue " << queueNum_sdm + 1 << " is Empty!" << endl;
            return;
        }

        cout << "\nQueue " << queueNum_sdm + 1 << " (Front -> Rear): ";
        for (int i_sdm = front_sdm[queueNum_sdm]; i_sdm <= rear_sdm[queueNum_sdm]; i_sdm++) {
            int index_sdm = queueNum_sdm * queueSize_sdm + i_sdm;
            cout << arr_sdm[index_sdm] << " ";
        }
        cout << endl;
    }
};

int main() {
    int numQueues_sdm, queueSize_sdm, choice_sdm, queueNum_sdm, value_sdm;


    cout << "\nEnter number of queues: ";
    cin >> numQueues_sdm;
    cout << "Enter size for each queue: ";
    cin >> queueSize_sdm;

    MultipleQueue_sdm mq_sdm(numQueues_sdm, queueSize_sdm);

    while (true) {
        cout << "\n--- Menu ---" << endl;
        cout << "1. Add to Queue" << endl;
        cout << "2. Delete from Queue" << endl;
        cout << "3. Display Queue" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        if (choice_sdm == 4) break;

        if (choice_sdm >= 1 && choice_sdm <= 3) {
            cout << "Enter queue number (1 - " << numQueues_sdm << "): ";
            cin >> queueNum_sdm;
            queueNum_sdm--;
        }

        switch (choice_sdm) {
            case 1:
                cout << "Enter value to add: ";
                cin >> value_sdm;
                mq_sdm.add_sdm(queueNum_sdm, value_sdm);
                break;

            case 2:
                mq_sdm.deleteElement_sdm(queueNum_sdm);
                break;

            case 3:
                mq_sdm.display_sdm(queueNum_sdm);
                break;

            default:
                cout << "\nInvalid choice! Try again." << endl;
        }
    }

    return 0;
}