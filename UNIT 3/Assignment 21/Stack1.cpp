/*5	Unit-III
Stack	1	WAP to build a simple stock price tracker that keeps a history of daily stock prices entered by the user. To allow users to go back and view or remove the most recent price, implement a stack using a linked list to store these integer prices.
Implement the following operations:
1.	record(price) – Add a new stock price (an integer) to the stack.
2.	remove() – Remove and return the most recent price (top of the stack).
3.	latest() – Return the most recent stock price without removing it.
4.	isEmpty() – Check if there are no prices recorded.	
*/

#include <iostream>
using namespace std;

// Node structure for linked list
struct Node {
    int price;
    Node* next;
};

// Stack class using linked list
class StockStack {
private:
    Node* top;

public:
    StockStack() 
    {
        top = nullptr;
    }

    // Add a new stock price
    void record(int price) {
        Node* newNode = new Node();
        newNode->price = price;
        newNode->next = top;
        top = newNode;
        cout << "Recorded price: " << price << endl;
    }

    // Remove and return the most recent price
    int remove() {
        if (isEmpty()) {
            cout << "Stack is empty. No price to remove." << endl;
            return -1;
        }
        Node* temp = nullptr;
        temp = top;
        int removedPrice = top->price;
        top = top->next;
        delete temp;
        return removedPrice;
    }

    // Return the most recent price without removing it
    int latest() {
        if (isEmpty()) {
            cout << "Stack is empty. No latest price." << endl;
            return -1;
        }
        return top->price;
    }

    // Check if the stack is empty
    bool isEmpty() {
        return top == nullptr;
    }
};

int main() {
    StockStack tracker;
    int choice, price;

    do {
        cout << "\n1. Record Price\n2. Remove Latest Price\n3. View Latest Price\n4. Check if Empty\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter stock price: ";
                cin >> price;
                tracker.record(price);
                break;
            case 2:
                price = tracker.remove();
                if (price != -1)
                    cout << "Removed price: " << price << endl;
                break;
            case 3:
                price = tracker.latest();
                if (price != -1)
                    cout << "Latest price: " << price << endl;
                break;
            case 4:
                if (tracker.isEmpty())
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
    } while (choice != 5);

    return 0;
}
