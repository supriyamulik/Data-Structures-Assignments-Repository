# **Assignment 21**

## **Title**

WAP to build a simple stock price tracker that keeps a history of daily stock prices entered by the user. To allow users to go back and view or remove the most recent price, implement a stack using a linked list to store these integer prices. Implement the following operations:

1. **record(price)** – Add a new stock price (an integer) to the stack.
2. **remove()** – Remove and return the most recent price (top of the stack).
3. **latest()** – Return the most recent stock price without removing it.
4. **isEmpty()** – Check if there are no prices recorded.

## **Theory**

A stack is a linear data structure that follows the Last-In-First-Out (LIFO) principle, making it ideal for tracking stock prices where the most recent entry needs to be accessed first. In this implementation, we use a singly linked list to create a dynamic stack that can grow and shrink as needed without any fixed size limitation.

**Key Concepts:**

1. **Stack Operations**:
   - **Push (record)**: Add a new element to the top of the stack
   - **Pop (remove)**: Remove and return the top element from the stack
   - **Peek (latest)**: View the top element without removing it
   - **isEmpty**: Check if the stack has any elements

2. **Linked List Implementation**:
   - Each node contains a stock price and a pointer to the next node
   - The top pointer always points to the most recently added node
   - New nodes are inserted at the beginning (top) for O(1) insertion
   - Deletion also occurs from the beginning for O(1) removal

3. **Advantages of Using Stack for Stock Tracking**:
   - LIFO behavior naturally matches the requirement to access recent prices first
   - Dynamic size allows unlimited price history
   - Efficient O(1) time complexity for all operations
   - Easy to implement undo functionality

**Algorithm Steps:**

**Record Operation:**
1. Create a new node with the given price
2. Set the new node's next pointer to the current top
3. Update top to point to the new node

**Remove Operation:**
1. Check if stack is empty
2. Store the top node's price
3. Move top pointer to the next node
4. Delete the old top node
5. Return the stored price

**Latest Operation:**
1. Check if stack is empty
2. Return the price at the top node without modification

**isEmpty Operation:**
1. Check if top pointer is nullptr
2. Return true if empty, false otherwise

## **Code**

```cpp
#include <iostream>
using namespace std;


struct Node_sdm {
    int price_sdm;
    Node_sdm* next_sdm;
};


class StockStack_sdm {
private:
    Node_sdm* top_sdm;

public:
    StockStack_sdm() {
        top_sdm = nullptr;
    }


    void record_sdm(int price_sdm) {
        Node_sdm* newNode_sdm = new Node_sdm();
        newNode_sdm->price_sdm = price_sdm;
        newNode_sdm->next_sdm = top_sdm;
        top_sdm = newNode_sdm;
        cout << "Recorded price: " << price_sdm << endl;
    }

    // Remove and return the most recent price
    int remove_sdm() {
        if (isEmpty_sdm()) {
            cout << "Stack is empty. No price to remove." << endl;
            return -1;
        }
        Node_sdm* temp_sdm = top_sdm;
        int removedPrice_sdm = top_sdm->price_sdm;
        top_sdm = top_sdm->next_sdm;
        delete temp_sdm;
        return removedPrice_sdm;
    }

    // Return the most recent price without removing it
    int latest_sdm() {
        if (isEmpty_sdm()) {
            cout << "Stack is empty. No latest price." << endl;
            return -1;
        }
        return top_sdm->price_sdm;
    }

    // Check if the stack is empty
    bool isEmpty_sdm() {
        return top_sdm == nullptr;
    }
};

int main() {
    StockStack_sdm tracker_sdm;
    int choice_sdm, price_sdm;

    do {
        cout << "\n1. Record Price\n2. Remove Latest Price\n3. View Latest Price\n4. Check if Empty\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                cout << "Enter stock price: ";
                cin >> price_sdm;
                tracker_sdm.record_sdm(price_sdm);
                break;
            case 2:
                price_sdm = tracker_sdm.remove_sdm();
                if (price_sdm != -1)
                    cout << "Removed price: " << price_sdm << endl;
                break;
            case 3:
                price_sdm = tracker_sdm.latest_sdm();
                if (price_sdm != -1)
                    cout << "Latest price: " << price_sdm << endl;
                break;
            case 4:
                if (tracker_sdm.isEmpty_sdm())
                    cout << "No prices recorded." << endl;
                else
                    cout << "There are prices recorded." << endl;
                break;
            case 5:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice! Try again." << endl;
        }
    } while (choice_sdm != 5);

    return 0;
}
```
---
## ***Output**
![alt text](image.png)
## **Conclusion**

The stock price tracker implementation successfully demonstrates the practical application of stack data structure using linked lists. This implementation provides an efficient solution for maintaining a history of stock prices with constant time complexity O(1) for all core operations including recording new prices, removing the most recent entry, and viewing the latest price without modification. 