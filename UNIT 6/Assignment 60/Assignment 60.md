# Assignment 60

## Title
Design and implement a smart college placement portal that uses advanced hashing techniques to efficiently manage student placement records with high performance and low collision probability, even under dynamic data growth.

## Theory
A hash table is a data structure that provides efficient insertion, search, and deletion operations using a hash function to map keys to indices in an array. For a smart college placement portal, we use separate chaining with a vector of linked lists to handle collisions, ensuring low collision probability and high performance.

Separate chaining uses a list at each index to store multiple records that hash to the same bucket, avoiding clustering issues in open addressing. The hash function is key % capacity, where capacity is the number of buckets (e.g., 11).

To handle dynamic data growth, the table can be resized by increasing the number of buckets and rehashing all records, maintaining load factor below a threshold (e.g., 0.75). This is not implemented in the code but can be added for scalability.

### Example of Separate Chaining
Suppose capacity = 11, insert ID 301.
- Hash: 301 % 11 = 8, insert in bucket 8.
- If another ID hashes to 8, add to the list in bucket 8.

### Diagramatic Representation
```
Hash Table (Capacity 11):
Bucket 0: [Record1] -> [Record2]
Bucket 1: nullptr
Bucket 2: [Record3]
...
Bucket 8: [Record for ID 301]
...
```
This design ensures efficient management of placement records with minimal collisions.

## Code
```cpp
#include <iostream>
#include <string>
#include <vector>
#include <list>

using namespace std;

// Simple placement record
struct PlacementRecord {
    int id;
    string name;
    string company;
    string position;
    double salary;
};

// Simple hash table using separate chaining (vector of lists)
class HashTable {
private:
    vector<list<PlacementRecord>> table;
    int capacity; // number of buckets

    int hash(int key) const {
        return key % capacity;
    }

public:
    // create table with given number of buckets (default 11)
    HashTable(int buckets = 11) : table(buckets), capacity(buckets) {}

    // insert or update
    void insert(const PlacementRecord &rec) {
        int idx = hash(rec.id);
        for (auto &r : table[idx]) {
            if (r.id == rec.id) {      // update existing
                r = rec;
                return;
            }
        }
        table[idx].push_back(rec);     // insert new
    }

    // search returns pointer to record or nullptr if not found
    PlacementRecord* search(int id) {
        int idx = hash(id);
        for (auto &r : table[idx]) {
            if (r.id == id) return &r;
        }
        return nullptr;
    }

    // remove returns true if deleted
    bool remove(int id) {
        int idx = hash(id);
        for (auto it = table[idx].begin(); it != table[idx].end(); ++it) {
            if (it->id == id) {
                table[idx].erase(it);
                return true;
            }
        }
        return false;
    }

    // display all records
    void display() const {
        for (int i = 0; i < capacity; ++i) {
            if (!table[i].empty()) {
                cout << "Bucket " << i << ":\n";
                for (const auto &r : table[i]) {
                    cout << "  ID=" << r.id << ", Name=" << r.name
                         << ", Company=" << r.company
                         << ", Position=" << r.position
                         << ", Salary=" << r.salary << '\n';
                }
            }
        }
    }
};

int main() {
    HashTable ht(11); // 11 buckets

    // sample inserts
    ht.insert({301, "Sunil ", "Google", "SWE", 120000});
    ht.insert({302, "Anil", "Microsoft", "DS", 110000});
    ht.insert({303, "Pranil", "Amazon", "Cloud", 130000});

    // search
    if (auto p = ht.search(302)) {
        cout << "Found: " << p->name << " at " << p->company << '\n';
    } else {
        cout << "Not found\n";
    }

    // delete
    if (ht.remove(302)) cout << "Deleted ID 302\n";
    else cout << "Delete failed\n";

    // display remaining
    cout << "All records:\n";
    ht.display();

    return 0;
}
```

## Output
```
![alt text](image.png)
```

## Conclusion
This program implements a smart college placement portal using a hash table with separate chaining for collision handling. It efficiently manages student placement records with operations for insertion, search, and deletion. The design ensures low collision probability through separate chaining and can be extended with dynamic resizing for handling data growth, providing high performance for a placement portal.
