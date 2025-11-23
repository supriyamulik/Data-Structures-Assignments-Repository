#include <iostream>
using namespace std;

// Node for linked list
class Node {
public:
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = nullptr;
    }
};

class HashTable {
private:
    int size;
    Node** table;   // array of linked list heads

    int hash(int key) {
        return key % size;
    }

public:
    HashTable(int s) {
        size = s;
        table = new Node*[size];
        for (int i = 0; i < size; i++)
            table[i] = nullptr;  // initialize all lists as empty
    }

    // Insert key into hash table
    void insert(int key) {
        int index = hash(key);
        Node* newNode = new Node(key);

        // Insert at beginning of linked list
        newNode->next = table[index];
        table[index] = newNode;
    }

    // Search key in hash table
    bool search(int key) {
        int index = hash(key);
        Node* temp = table[index];

        while (temp != nullptr) {
            if (temp->data == key)
                return true;
            temp = temp->next;
        }
        return false;
    }

    // Delete key from hash table
    bool remove(int key) {
        int index = hash(key);
        Node* temp = table[index];
        Node* prev = nullptr;

        while (temp != nullptr) {
            if (temp->data == key) {
                if (prev == nullptr)
                    table[index] = temp->next;  // delete first node
                else
                    prev->next = temp->next;

                delete temp;
                return true;
            }
            prev = temp;
            temp = temp->next;
        }
        return false;
    }

    // Display hash table
    void display() {
        for (int i = 0; i < size; i++) {
            cout << i << " --> ";
            Node* temp = table[i];
            while (temp != nullptr) {
                cout << temp->data << " ";
                temp = temp->next;
            }
            cout << "\n";
        }
    }
};

int main() {
    HashTable ht(7);

    ht.insert(10);
    ht.insert(20);
    ht.insert(5);
    ht.insert(15);
    ht.insert(7);
    ht.insert(33);  // collision happens here

    cout << "Hash Table:\n";
    ht.display();

    cout << "\nSearching 15: " 
         << (ht.search(15) ? "Found" : "Not Found") << endl;

    cout << "\nDeleting 20: "
         << (ht.remove(20) ? "Deleted" : "Not Found") << endl;

    cout << "\nHash Table After Deletion:\n";
    ht.display();

    return 0;
}
