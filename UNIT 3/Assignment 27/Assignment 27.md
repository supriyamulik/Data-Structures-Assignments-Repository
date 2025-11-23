# **Assignment 27**

## **Title**

Pizza parlour accepting maximum n orders. Orders are served on an FCFS basis. Order once placed can't be cancelled. Write C++ program to simulate the system using circular QUEUE.

## **Theory**

A circular queue is a linear data structure that follows the First-Come-First-Served (FCFS) principle with efficient space utilization by connecting the end of the queue back to the beginning. This makes it ideal for systems with a fixed capacity like a pizza parlour that can handle a maximum number of orders at once.

**Key Concepts:**

1. **Circular Queue Structure**:
   - Fixed-size array implementation
   - Front pointer indicates the first order position
   - Rear pointer indicates the last order position
   - When rear reaches the end, it wraps around to the beginning if space is available

2. **Queue States**:
   - **Empty**: front == -1
   - **Full**: (rear + 1) % size == front
   - **Normal**: Orders between front and rear (circularly)

3. **FCFS (First-Come-First-Served)**:
   - Orders are placed at the rear
   - Orders are served from the front
   - No cancellation allowed once placed
   - Maintains strict order of service

4. **Circular Behavior**:
   - Uses modulo arithmetic: (index + 1) % size
   - Prevents wasted space in the array
   - Allows reuse of freed positions at the front

**Algorithm Steps:**

**Place Order (Enqueue):**
1. Check if queue is full using: (rear + 1) % size == front
2. If full, reject the order
3. If empty, set front = rear = 0
4. Otherwise, rear = (rear + 1) % size
5. Store order at rear position

**Serve Order (Dequeue):**
1. Check if queue is empty (front == -1)
2. If empty, display no orders message
3. Retrieve order at front position
4. If only one order, reset front = rear = -1
5. Otherwise, front = (front + 1) % size

**Display Orders:**
1. Check if queue is empty
2. Traverse circularly from front to rear
3. Display all pending orders

## **Code**

```cpp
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
```
## **Output**
![alt text](image.png)

## **Conclusion**

The circular queue implementation for the pizza parlour order management system demonstrates efficient space utilization and optimal performance for fixed-capacity service systems operating on FCFS principles. The circular nature eliminates the wasted space problem inherent in linear queues by reusing positions freed at the front when orders are served, achieving maximum capacity utilization with O(1) time complexity for both order placement and service operations. 