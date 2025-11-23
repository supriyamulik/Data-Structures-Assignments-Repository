# Assignment 58

## Title
WAP to simulate employee databases as a hash table. Search a particular faculty by using Mid square method as a hash function for linear probing method of collision handling technique. Assume suitable data for faculty record.

## Theory
A hash table is a data structure that maps keys to values using a hash function. The mid-square method is a hashing technique where the key is squared, and the middle digits of the result are used as the hash value.

In this program, we simulate a faculty database using a hash table with linear probing for collision handling. The hash function uses the mid-square method: square the key, convert to string, take the middle digit, and mod by table size.

Linear probing resolves collisions by checking the next slot in the array until an empty slot is found for insertion or the key is found for search.

### Example of Mid-Square Hash Function
Suppose key = 101, table size = 10.
- Square: 101 * 101 = 10201
- String: "10201", length 5, middle index 2, digit '2'
- Hash: 2 % 10 = 2

### Diagramatic Representation
```
Hash Table (Size 10):
Index: 0 -> nullptr
       1 -> Faculty1
       2 -> Faculty2 (after mid-square)
       3 -> nullptr
       ...
```
Linear probing: If index 2 is occupied, probe to 3, 4, etc.

The program inserts faculty records and searches by ID using this method.

## Code
```cpp
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <limits>

using namespace std;

enum SlotState { EMPTY, OCCUPIED, DELETED };

struct Faculty {
    int id;
    string name;
    string department;
    int age;
    double salary;
};

struct HashSlot {
    SlotState state;
    Faculty data;
    HashSlot() : state(EMPTY), data({0, "", "", 0, 0.0}) {}
};

int digits_count_int(long long x) {
    if (x == 0) return 1;
    if (x < 0) x = -x;
    int d = 0;
    while (x > 0) { x /= 10; ++d; }
    return d;
}

// Mid-square hash: square key, take middle r digits where r = digits in table size.
// Returns an index in [0, size-1].
int midSquareHash(int key, int tableSize) {
    if (tableSize <= 1) return 0;
    long long k = key;
    if (k < 0) k = -k;
    long long sq = k * k; // square (watch for overflow for very large keys)
    int d_sq = digits_count_int(sq);
    int r = digits_count_int(tableSize - 1); // number of digits needed for table index space
    // If tableSize is power of 10 (like 10,100) r will be digits-1 for correct sizing; using tableSize-1 helps.
    if (r <= 0) r = 1;

    // If squared has fewer digits than r, fallback to simple modulo
    if (d_sq <= r) {
        return static_cast<int>(sq % tableSize);
    }

    int start = (d_sq - r) / 2; // zero-based start index from left
    // Extract middle r digits from sq
    // Convert to string and substring (simple, safe).
    string s = to_string(sq);
    string midstr = s.substr(start, r);
    long long midval = 0;
    try {
        midval = stoll(midstr);
    } catch (...) {
        midval = 0;
    }
    return static_cast<int>(midval % tableSize);
}

class HashTable {
private:
    vector<HashSlot> table;
    int size;
    int count;

public:
    HashTable(int s) : size(s), count(0) {
        if (size <= 0) size = 10;
        table.resize(size);
    }

    bool isFull() const {
        return count == size;
    }

    // Insert or update (if ID exists) using linear probing
    bool insert(const Faculty& f) {
        if (isFull()) {
            cout << "Hash table is full. Cannot insert.\n";
            return false;
        }
        int index = midSquareHash(f.id, size);
        int i = 0;
        int firstDeleted = -1;

        while (i < size) {
            int idx = (index + i) % size;
            if (table[idx].state == EMPTY) {
                // prefer earlier deleted slot if found
                int place = (firstDeleted != -1) ? firstDeleted : idx;
                table[place].data = f;
                table[place].state = OCCUPIED;
                ++count;
                return true;
            } else if (table[idx].state == DELETED) {
                // record first deleted spot but continue to check for duplicate id
                if (firstDeleted == -1) firstDeleted = idx;
            } else if (table[idx].state == OCCUPIED) {
                if (table[idx].data.id == f.id) {
                    // ID exists -> update (replacement)
                    table[idx].data = f;
                    return true;
                }
            }
            ++i;
        }

        // If we found a deleted slot earlier, put record there
        if (firstDeleted != -1) {
            table[firstDeleted].data = f;
            table[firstDeleted].state = OCCUPIED;
            ++count;
            return true;
        }

        cout << "Insertion failed (table appears full).\n";
        return false;
    }

    // Search for faculty by id; returns index or -1 if not found
    int searchIndex(int id) const {
        int index = midSquareHash(id, size);
        int i = 0;
        while (i < size) {
            int idx = (index + i) % size;
            if (table[idx].state == EMPTY) {
                // empty slot encountered -> not present (because insertion would have stopped here)
                return -1;
            } else if (table[idx].state == OCCUPIED && table[idx].data.id == id) {
                return idx;
            }
            // else continue probing (for DELETED or OCCUPIED with different id)
            ++i;
        }
        return -1;
    }

    // Returns pointer to Faculty or nullptr
    Faculty* search(int id) {
        int idx = searchIndex(id);
        if (idx == -1) return nullptr;
        return &table[idx].data;
    }

    bool remove(int id) {
        int idx = searchIndex(id);
        if (idx == -1) return false;
        table[idx].state = DELETED;
        // optional: wipe data
        table[idx].data = {0, "", "", 0, 0.0};
        --count;
        return true;
    }

    void display() const {
        cout << "\nHash Table (size=" << size << ", used=" << count << ")\n";
        cout << "Index | State     | ID    | Name                 | Dept                 | Age | Salary\n";
        cout << "-------------------------------------------------------------------------------\n";
        for (int i = 0; i < size; ++i) {
            cout << i << "\t";
            if (table[i].state == EMPTY) {
                cout << "EMPTY\n";
            } else if (table[i].state == DELETED) {
                cout << "DELETED\n";
            } else {
                const Faculty& f = table[i].data;
                cout << "OCCUPIED\t"
                     << f.id << "\t"
                     << (f.name.size() > 20 ? f.name.substr(0, 20) : f.name) << "\t"
                     << (f.department.size() > 20 ? f.department.substr(0, 20) : f.department) << "\t"
                     << f.age << "\t" << f.salary << "\n";
            }
        }
    }
};

// Helper to read integer safely
int readInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Invalid integer. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double d;
    while (true) {
        cout << prompt;
        if (cin >> d) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return d;
        }
        cout << "Invalid number. Try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

int main() {
    cout << "Faculty Database Simulation using Mid-Square Hash + Linear Probing\n";
    int tableSize = readInt("Enter hash table size (suggest: 7, 10, 13, 19 etc.): ");
    HashTable ht(tableSize);

    // Insert some assumed sample data
    vector<Faculty> sample = {
        {101, "Dr. Alice",   "Computer Science", 45, 85000.0},
        {102, "Dr. Bob",     "Mathematics",      50, 90000.0},
        {205, "Dr. Clara",   "Physics",          39, 78000.0},
        {310, "Dr. Daniel",  "Electronics",      42, 82000.0},
        {423, "Dr. Ethan",   "Chemistry",        37, 76000.0}
    };
    for (const auto& f : sample) ht.insert(f);

    while (true) {
        cout << "\n--- Menu ---\n"
             << "1. Insert faculty record\n"
             << "2. Search faculty by ID\n"
             << "3. Delete faculty by ID\n"
             << "4. Display hash table\n"
             << "5. Exit\n"
             << "Choose option: ";
        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            Faculty f;
            f.id = readInt("Enter ID: ");
            f.name = readLine("Enter name: ");
            f.department = readLine("Enter department: ");
            f.age = readInt("Enter age: ");
            f.salary = readDouble("Enter salary: ");
            if (ht.insert(f)) cout << "Inserted/Updated successfully.\n";
            else cout << "Insert failed.\n";
        } else if (choice == 2) {
            int id = readInt("Enter ID to search: ");
            Faculty* res = ht.search(id);
            if (res) {
                cout << "Found -> ID: " << res->id << ", Name: " << res->name
                     << ", Dept: " << res->department << ", Age: " << res->age
                     << ", Salary: " << res->salary << "\n";
            } else {
                cout << "Record not found.\n";
            }
        } else if (choice == 3) {
            int id = readInt("Enter ID to delete: ");
            if (ht.remove(id)) cout << "Record deleted.\n";
            else cout << "ID not found.\n";
        } else if (choice == 4) {
            ht.display();
        } else if (choice == 5) {
            cout << "Exiting.\n";
            break;
        } else {
            cout << "Invalid option. Pick 1-5.\n";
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
This program demonstrates the mid-square hash function with linear probing for collision resolution in a hash table simulating a faculty database. The mid-square method provides a simple way to generate hash values, and linear probing ensures efficient handling of collisions. The implementation allows for insertion and search operations, showcasing the practical application of these hashing techniques in data structures.
