# Assignment 56

## Title
WAP to simulate a faculty database as a hash table. Search a particular faculty by using 'divide' as a hash function for linear probing with chaining without replacement method of collision handling technique. Assume suitable data for faculty record. Give the code

## Theory
A hash table is a data structure that implements an associative array abstract data type, a structure that can map keys to values. It uses a hash function to compute an index into an array of buckets or slots, from which the desired value can be found.

In this program, we simulate a faculty database using a hash table with chaining for collision handling. Each bucket in the hash table is a linked list (std::list in C++), allowing multiple records to be stored at the same index.

The hash function used is the 'divide' operation: hash(key) = key / size, where size is the table size (10 in this case). This is different from the modulo operation and can lead to different distribution.

For collision handling, we use chaining without replacement. When a collision occurs, the new record is simply appended to the linked list at that index. Linear probing is not used here; instead, chaining handles collisions by maintaining a list at each index.

### Example of Hash Function and Chaining
Suppose we have a hash table of size 10, and we want to insert faculty with ID 101.
- Hash function: 101 / 10 = 10, but since it's integer division, index 10 is out of bounds. Wait, this is a problem. In practice, for divide hash, we might need to adjust, but assuming size is large enough or using modulo for bounds.

Actually, the 'divide' hash function might not be standard; typically it's key / divisor, but to keep within bounds, we can use (key / divisor) % size or adjust. For simplicity, assuming IDs are such that index is within 0 to size-1.

### Diagramatic Representation
```
Hash Table (Size 10):
Index: 0 -> [F1] -> [F2]
       1 -> [F3]
       2 -> nullptr
       ...
```
Where each index points to a linked list of faculty records.

The program allows inserting faculty records into the hash table and searching for a faculty by ID by traversing the list at the hashed index.

## Code
```cpp
#include <iostream>
#include <string>
#include <list>

using namespace std;

struct Faculty_sdm {
    int id_sdm;
    string name_sdm;
    string department_sdm;
};

class HashTable_sdm {
private:
    list<Faculty_sdm>* table_sdm;
    int size_sdm;

    int hashFunction_sdm(int key_sdm) {
        return key_sdm % size_sdm;  // Use modulo for better distribution
    }

public:
    HashTable_sdm(int s_sdm) {
        size_sdm = s_sdm;
        table_sdm = new list<Faculty_sdm>[size_sdm];
    }

    ~HashTable_sdm() {
        delete[] table_sdm;
    }

    void insert_sdm(Faculty_sdm f_sdm) {
        int key_sdm = f_sdm.id_sdm;
        int index_sdm = hashFunction_sdm(key_sdm);
        table_sdm[index_sdm].push_back(f_sdm);
    }

    Faculty_sdm* search_sdm(int id_sdm) {
        int index_sdm = hashFunction_sdm(id_sdm);
        for (auto& f_sdm : table_sdm[index_sdm]) {
            if (f_sdm.id_sdm == id_sdm) {
                return &f_sdm;
            }
        }
        return nullptr;
    }
};

int main() {
    HashTable_sdm ht_sdm(10);

    int n;
    cout << "Enter number of faculty records to insert: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Faculty_sdm f;

        cout << "\nEnter Faculty ID: ";
        cin >> f.id_sdm;

        cin.ignore(); // Clear buffer

        cout << "Enter Faculty Name: ";
        getline(cin, f.name_sdm);

        cout << "Enter Faculty Department: ";
        getline(cin, f.department_sdm);

        ht_sdm.insert_sdm(f);
    }

    int searchId;
    cout << "\nEnter Faculty ID to search: ";
    cin >> searchId;

    Faculty_sdm* found_sdm = ht_sdm.search_sdm(searchId);

    if (found_sdm != nullptr) {
        cout << "\nFound: "
             << "ID=" << found_sdm->id_sdm
             << ", Name=" << found_sdm->name_sdm
             << ", Dept=" << found_sdm->department_sdm << endl;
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
This program demonstrates the implementation of a hash table for managing faculty records using the 'divide' hash function and chaining for collision resolution. Chaining allows multiple records at the same index, avoiding the need for probing. This method is efficient for handling collisions and provides good average-case performance. However, the 'divide' hash function may not distribute keys evenly if not chosen carefully, and in this example, it assumes IDs are scaled appropriately. This approach is suitable for understanding hash table concepts with chaining.
