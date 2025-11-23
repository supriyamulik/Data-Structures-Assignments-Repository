#include <iostream>
using namespace std;

class CircularQueue_sdm {
private:
    int* orders_sdm;
    int front_sdm;
    int rear_sdm;
    int maxSize_sdm;

public:
    CircularQueue_sdm(int size_sdm) {
        maxSize_sdm = size_sdm;
        orders_sdm = new int[maxSize_sdm];
        front_sdm = -1;
        rear_sdm = -1;
    }

    ~CircularQueue_sdm() {
        delete[] orders_sdm;
    }

    bool isFull_sdm() {
        return (rear_sdm + 1) % maxSize_sdm == front_sdm;
    }

    bool isEmpty_sdm() {
        return front_sdm == -1;
    }

    void placeOrder_sdm(int orderID_sdm) {
        if (isFull_sdm()) {
            cout << "\nPizza parlour is full! Cannot accept order " << orderID_sdm << endl;
            return;
        }

        if (isEmpty_sdm()) {
            front_sdm = rear_sdm = 0;
        } else {
            rear_sdm = (rear_sdm + 1) % maxSize_sdm;
        }

        orders_sdm[rear_sdm] = orderID_sdm;
        cout << "\nOrder " << orderID_sdm << " placed successfully!" << endl;
    }

    void serveOrder_sdm() {
        if (isEmpty_sdm()) {
            cout << "\nNo orders to serve!" << endl;
            return;
        }

        int servedOrder_sdm = orders_sdm[front_sdm];
        cout << "\nOrder " << servedOrder_sdm << " has been served!" << endl;

        if (front_sdm == rear_sdm) {
            front_sdm = rear_sdm = -1;
        } else {
            front_sdm = (front_sdm + 1) % maxSize_sdm;
        }
    }

    void displayOrders_sdm() {
        if (isEmpty_sdm()) {
            cout << "\nNo pending orders!" << endl;
            return;
        }

        cout << "\n--- Pending Orders ---" << endl;
        int i_sdm = front_sdm;
        int position_sdm = 1;

        while (true) {
            cout << position_sdm << ". Order ID: " << orders_sdm[i_sdm] << endl;
            if (i_sdm == rear_sdm) break;
            i_sdm = (i_sdm + 1) % maxSize_sdm;
            position_sdm++;
        }
        cout << "----------------------" << endl;
    }
};

int main() {
    int maxOrders_sdm, choice_sdm, orderID_sdm;

    cout << "\nEnter maximum number of orders: ";
    cin >> maxOrders_sdm;

    CircularQueue_sdm pizzaQueue_sdm(maxOrders_sdm);

    while (true) {
        cout << "\n--- Menu ---" << endl;
        cout << "1. Place Order" << endl;
        cout << "2. Serve Order" << endl;
        cout << "3. Display Pending Orders" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                cout << "\nEnter Order ID: ";
                cin >> orderID_sdm;
                pizzaQueue_sdm.placeOrder_sdm(orderID_sdm);
                break;

            case 2:
                pizzaQueue_sdm.serveOrder_sdm();
                break;

            case 3:
                pizzaQueue_sdm.displayOrders_sdm();
                break;

            case 4:
                cout << "\nThank you for using Pizza Parlour System!" << endl;
                return 0;

            default:
                cout << "\nInvalid choice! Please try again." << endl;
        }
    }

    return 0;
}