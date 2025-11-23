#include <iostream>
#include <vector>
#include <list>

using namespace std;

class HashTable {
private:
    int capacity;
    vector<list<int>> table;  // each index stores a linked list

    int hash(int key) {
        return key % capacity;
    }

public:
    HashTable(int size) {
        capacity = size;
        table.resize(size);
    }

    // Insert key
    void insert(int key) {
        int index = hash(key);
        table[index].push_back(key);
    }

    // Search key
    bool search(int key) {
        int index = hash(key);
        for (int x : table[index]) {
            if (x == key) return true;
        }
        return false;
    }

    // Delete key
    bool remove(int key) {
        int index = hash(key);
        auto &chain = table[index];

        for (auto it = chain.begin(); it != chain.end(); it++) {
            if (*it == key) {
                chain.erase(it);
                return true;
            }
        }
        return false;
    }

    // Display table
    void display() {
        for (int i = 0; i < capacity; i++) {
            cout << i << " --> ";
            for (int x : table[i]) {
                cout << x << " ";
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable ht(7);

    int n;
    cout << "Enter the number of elements to insert: ";
    cin >> n;

    cout << "Enter " << n << " values:\n";
    for (int i = 0; i < n; i++) {
        int val;
        cin >> val;
        ht.insert(val);
    }

    cout << "Hash Table:\n";
    ht.display();

    return 0;
}
