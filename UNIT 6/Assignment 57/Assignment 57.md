# Assignment 57

## Title
WAP to simulate a faculty database as a hash table. Search a particular faculty by using MOD as a hash function for linear probing with chaining with replacement method of collision handling technique. Assume suitable data for faculty record. Give the code

## Theory
A hash table is a data structure that implements an associative array abstract data type, a structure that can map keys to values. It uses a hash function to compute an index into an array of buckets or slots, from which the desired value can be found.

In this program, we simulate a faculty database using a hash table with chaining for collision handling, specifically with replacement. Each bucket in the hash table is a linked list (std::list in C++), allowing multiple records to be stored at the same index.

The hash function used is the MOD operation: hash(key) = key % size, where size is the table size (10 in this case).

For collision handling, we use chaining with replacement. When inserting a record, if a record with the same ID already exists in the list at the hashed index, it is replaced with the new record. Otherwise, the new record is appended to the list. This is different from without replacement, where duplicates would be added without replacing.

Linear probing is not used here; instead, chaining handles collisions by maintaining a list at each index.

### Example of Hash Function and Chaining with Replacement
Suppose we have a hash table of size 10, and we insert faculty with ID 101.
- Hash function: 101 % 10 = 1, insert at index 1.
- If we insert another with ID 101, it replaces the existing one at index 1.

### Diagramatic Representation
```
Hash Table (Size 10):
Index: 0 -> [F1] -> [F2]
       1 -> [F3] (replaced if duplicate ID)
       2 -> nullptr
       ...
```
Where each index points to a linked list of faculty records, with replacement for duplicates.

The program allows inserting faculty records into the hash table (with replacement for duplicates) and searching for a faculty by ID by traversing the list at the hashed index.

## Code
```cpp
#include <iostream>
#include <string>
#include <list>
#include <limits>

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

    int hashFunction_sdm(int key_sdm) const {
        if (key_sdm < 0) key_sdm = -key_sdm;
        return key_sdm % size_sdm;
    }

public:
    HashTable_sdm(int s_sdm) {
        if (s_sdm <= 0) s_sdm = 10;
        size_sdm = s_sdm;
        table_sdm = new list<Faculty_sdm>[size_sdm];
    }

    ~HashTable_sdm() {
        delete[] table_sdm;
    }

    // Insert or replace existing record with same ID
    void insert_sdm(const Faculty_sdm& f_sdm) {
        int key_sdm = f_sdm.id_sdm;
        int index_sdm = hashFunction_sdm(key_sdm);
        for (auto it_sdm = table_sdm[index_sdm].begin(); it_sdm != table_sdm[index_sdm].end(); ++it_sdm) {
            if (it_sdm->id_sdm == key_sdm) {
                *it_sdm = f_sdm; // replace existing
                return;
            }
        }
        table_sdm[index_sdm].push_back(f_sdm);
    }

    // Search: returns pointer to element inside the list (valid until removed)
    Faculty_sdm* search_sdm(int id_sdm) {
        int index_sdm = hashFunction_sdm(id_sdm);
        for (auto& f_sdm : table_sdm[index_sdm]) {
            if (f_sdm.id_sdm == id_sdm) {
                return &f_sdm;
            }
        }
        return nullptr;
    }

    // Remove by id; returns true if removed
    bool remove_sdm(int id_sdm) {
        int index_sdm = hashFunction_sdm(id_sdm);
        for (auto it_sdm = table_sdm[index_sdm].begin(); it_sdm != table_sdm[index_sdm].end(); ++it_sdm) {
            if (it_sdm->id_sdm == id_sdm) {
                table_sdm[index_sdm].erase(it_sdm);
                return true;
            }
        }
        return false;
    }

    // Display contents: each bucket and its chained nodes
    void display_all() const {
        cout << "\nHash Table Contents (size = " << size_sdm << ")\n";
        for (int i = 0; i < size_sdm; ++i) {
            cout << "Bucket [" << i << "]:";
            if (table_sdm[i].empty()) {
                cout << " (empty)\n";
                continue;
            }
            for (const auto& f : table_sdm[i]) {
                cout << " -> {ID:" << f.id_sdm << ", Name:" << f.name_sdm << ", Dept:" << f.department_sdm << "}";
            }
            cout << "\n";
        }
    }
};

// Utility: clear remaining newline in cin before getline
void flush_stdin_line() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Read an integer safely
int read_int(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            flush_stdin_line();
            return x;
        } else {
            cout << "Invalid integer. Try again.\n";
            cin.clear();
            flush_stdin_line();
        }
    }
}

int main() {
    int tableSize = read_int("Enter hash table size (suggest 7-20): ");
    HashTable_sdm ht_sdm(tableSize);

    // Optional: pre-insert sample data (comment out if not needed)
    ht_sdm.insert_sdm({101, "Dr. Alice", "Computer Science"});
    ht_sdm.insert_sdm({102, "Dr. Bob", "Mathematics"});
    ht_sdm.insert_sdm({103, "Dr. Charlie", "Physics"});

    while (true) {
        cout << "\n--- Faculty Hash Table Menu ---\n"
             << "1. Insert / Update faculty\n"
             << "2. Search by ID\n"
             << "3. Delete by ID\n"
             << "4. Display all buckets\n"
             << "5. Exit\n"
             << "Choose option: ";

        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            flush_stdin_line();
            continue;
        }
        flush_stdin_line();

        if (choice == 1) {
            Faculty_sdm f;
            f.id_sdm = read_int("Enter Faculty ID: ");
            cout << "Enter Faculty Name: ";
            getline(cin, f.name_sdm);
            cout << "Enter Faculty Department: ";
            getline(cin, f.department_sdm);
            ht_sdm.insert_sdm(f);
            cout << "Inserted/Updated successfully.\n";
        } else if (choice == 2) {
            int id = read_int("Enter Faculty ID to search: ");
            Faculty_sdm* res = ht_sdm.search_sdm(id);
            if (res) {
                cout << "Found: ID=" << res->id_sdm
                     << ", Name=" << res->name_sdm
                     << ", Dept=" << res->department_sdm << "\n";
            } else {
                cout << "Faculty not found.\n";
            }
        } else if (choice == 3) {
            int id = read_int("Enter Faculty ID to delete: ");
            bool removed = ht_sdm.remove_sdm(id);
            cout << (removed ? "Record deleted.\n" : "ID not found.\n");
        } else if (choice == 4) {
            ht_sdm.display_all();
        } else if (choice == 5) {
            cout << "Exiting.\n";
            break;
        } else {
            cout << "Invalid choice. Pick 1-5.\n";
        }
    }

    return 0;
}

```

## Output
```
![alt text](image.png)
```

## Conclusion
This program demonstrates the implementation of a hash table for managing faculty records using the MOD hash function and chaining with replacement for collision resolution. The replacement mechanism ensures that only the latest record for a given ID is kept, which can be useful for updates. Chaining allows multiple records at the same index, providing flexibility in handling collisions. This approach is efficient for average-case operations and helps in understanding advanced collision handling techniques in hash tables.
