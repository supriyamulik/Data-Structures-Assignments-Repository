# Assignment 55

## Title
WAP to simulate a faculty database as a hash table. Search a particular faculty by using MOD as a hash function for linear probing method of collision handling technique. Assume suitable data for faculty record.

## Theory
A hash table is a data structure that implements an associative array abstract data type, a structure that can map keys to values. It uses a hash function to compute an index into an array of buckets or slots, from which the desired value can be found.

In this program, we simulate a faculty database using a hash table. Each faculty record consists of an ID (integer), name (string), and department (string). The hash function used is the MOD operation: hash(key) = key % size, where size is the table size (10 in this case).

For collision handling, we use linear probing. When a collision occurs (two keys hash to the same index), we probe the next slot in the table (index + 1) % size until an empty slot is found for insertion or the key is found for search. This method is simple but can lead to clustering.

### Example of Hash Function and Linear Probing
Suppose we have a hash table of size 10, and we want to insert faculty with ID 101.
- Hash function: 101 % 10 = 1, so index 1.
- If index 1 is empty, insert there.
- If occupied, probe to index 2, then 3, etc., until an empty slot is found.

### Diagramatic Representation
```
Hash Table (Size 10):
Index: 0  1  2  3  4  5  6  7  8  9
Value: -  F1 -  F2 F3 -  -  -  -  -
```
Where F1, F2, F3 are faculty records at their hashed or probed positions.

The program allows inserting faculty records into the hash table and searching for a faculty by ID. If the faculty is found, their details are displayed; otherwise, a "not found" message is shown.

## Code
```cpp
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
```

## Output
```
![alt text](image.png)
```

## Conclusion
This program demonstrates the implementation of a hash table for managing faculty records, utilizing the MOD hash function and linear probing for collision resolution. It efficiently handles insertion and search operations, providing a basic database simulation. The use of linear probing ensures that collisions are resolved by finding the next available slot, though it may lead to performance issues in high-load scenarios due to clustering. This approach is suitable for small-scale applications and serves as a foundation for understanding hash table concepts in data structures.
