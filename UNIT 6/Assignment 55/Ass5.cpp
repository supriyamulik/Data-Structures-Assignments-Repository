#include <iostream>
#include <string>

using namespace std;

struct Faculty {
    int id;
    string name;
    string department;
};

class HashTable {
private:
    Faculty** table;
    int size;
    int hashFunction(int key) {
        return key % size;
    }
public:
    HashTable(int s) {
        size = s;
        table = new Faculty*[size];
        for (int i = 0; i < size; i++) {
            table[i] = nullptr;
        }
    }
    ~HashTable() {
        for (int i = 0; i < size; i++) {
            if (table[i] != nullptr) {
                delete table[i];
            }
        }
        delete[] table;
    }
    void insert(Faculty f) {
        int key = f.id;
        int index = hashFunction(key);
        int originalIndex = index;
        while (table[index] != nullptr) {
            index = (index + 1) % size;
            if (index == originalIndex) {
                cout << "Hash table is full!" << endl;
                return;
            }
        }
        table[index] = new Faculty(f);
    }
    Faculty* search(int id) {
        int index = hashFunction(id);
        int originalIndex = index;
        while (table[index] != nullptr) {
            if (table[index]->id == id) {
                return table[index];
            }
            index = (index + 1) % size;
            if (index == originalIndex) {
                break;
            }
        }
        return nullptr;
    }
};

int main() {
    HashTable ht(10);
    // Sample data
    Faculty f1 = {101, "Dr. Rajana Mhale", "Computer Science"};
    Faculty f2 = {102, "Dr. Stephen Mal=rl", "Mathematics"};
    Faculty f3 = {103, "Dr. Charlie Cabbage", "Physics"};
    ht.insert(f1);
    ht.insert(f2);
    ht.insert(f3);
    // Search
    Faculty* found = ht.search(102);
    if (found != nullptr) {
        cout << "Found: ID=" << found->id << ", Name=" << found->name << ", Dept=" << found->department << endl;
    } else {
        cout << "Faculty not found." << endl;
    }
    return 0;
}
