# Assignment 59

## Title
WAP to simulate student databases as a hash table. a student database management system using hashing techniques to allow efficient insertion, search, and deletion of student records. Give the code

## Theory
A hash table is a data structure that provides efficient insertion, search, and deletion operations using a hash function to map keys to indices in an array. This program simulates a student database management system using a hash table with the MOD hash function (key % size) and linear probing for collision handling.

Linear probing resolves collisions by placing the colliding element in the next available slot in the array. The hash table supports:
- Insertion: Add a student record, probing for an empty slot if collision occurs.
- Search: Find a student by ID, probing until found or table end.
- Deletion: Remove a student by ID, setting the slot to nullptr.

### Example of MOD Hash Function and Linear Probing
Suppose table size = 10, insert student ID 201.
- Hash: 201 % 10 = 1, insert at index 1.
- If index 1 occupied, probe to 2, 3, etc.

### Diagramatic Representation
```
Hash Table (Size 10):
Index: 0 -> nullptr
       1 -> Student1
       2 -> Student2 (after probing)
       3 -> nullptr
       ...
```
Operations demonstrate efficient management of student records.

## Code
```cpp
#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

// Slot states for open-addressing linear probing
enum SlotState { EMPTY, OCCUPIED, DELETED };

// Student record
struct Student {
    int id;
    string name;
    string course;
    int year;
    double gpa;
};

// Table slot
struct HashSlot {
    SlotState state;
    Student data;
    HashSlot() : state(EMPTY), data({0, "", "", 0, 0.0}) {}
};

// --- Utility functions ---
int digits_count_longlong(long long x) {
    if (x == 0) return 1;
    if (x < 0) x = -x;
    int d = 0;
    while (x > 0) { x /= 10; ++d; }
    return d;
}

// Mid-square hash: square key, extract middle r digits where r = digits in (tableSize - 1)
// Returns index in [0, tableSize-1]
int midSquareHash(int key, int tableSize) {
    if (tableSize <= 1) return 0;
    long long k = key;
    if (k < 0) k = -k;
    long long sq = k * k; // watch integer sizes for very large keys
    int d_sq = digits_count_longlong(sq);
    int r = digits_count_longlong(tableSize - 1); // number of digits to extract
    if (r <= 0) r = 1;

    if (d_sq <= r) {
        return static_cast<int>(sq % tableSize);
    }

    int start = (d_sq - r) / 2; // start index (0-based from left)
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

// --- Hash Table class with linear probing ---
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

    bool isFull() const { return count == size; }

    // Insert or update (if same id exists)
    bool insert(const Student& st) {
        if (isFull()) {
            cout << "Hash table full. Cannot insert.\n";
            return false;
        }
        int index = midSquareHash(st.id, size);
        int i = 0;
        int firstDeleted = -1;

        while (i < size) {
            int idx = (index + i) % size;
            if (table[idx].state == EMPTY) {
                int place = (firstDeleted != -1) ? firstDeleted : idx;
                table[place].data = st;
                table[place].state = OCCUPIED;
                ++count;
                return true;
            } else if (table[idx].state == DELETED) {
                if (firstDeleted == -1) firstDeleted = idx;
            } else if (table[idx].state == OCCUPIED) {
                if (table[idx].data.id == st.id) {
                    // Update existing record (replacement)
                    table[idx].data = st;
                    return true;
                }
            }
            ++i;
        }

        // If found a deleted slot earlier, use it
        if (firstDeleted != -1) {
            table[firstDeleted].data = st;
            table[firstDeleted].state = OCCUPIED;
            ++count;
            return true;
        }

        cout << "Insertion failed: table appears full.\n";
        return false;
    }

    // Search index using linear probing; -1 if not found
    int searchIndex(int id) const {
        int index = midSquareHash(id, size);
        int i = 0;
        while (i < size) {
            int idx = (index + i) % size;
            if (table[idx].state == EMPTY) {
                // If we hit an EMPTY during probing, record is not present
                return -1;
            } else if (table[idx].state == OCCUPIED && table[idx].data.id == id) {
                return idx;
            }
            ++i;
        }
        return -1;
    }

    // Return pointer to student or nullptr
    Student* search(int id) {
        int idx = searchIndex(id);
        if (idx == -1) return nullptr;
        return &table[idx].data;
    }

    // Delete record by id (mark DELETED)
    bool remove(int id) {
        int idx = searchIndex(id);
        if (idx == -1) return false;
        table[idx].state = DELETED;
        table[idx].data = {0, "", "", 0, 0.0};
        --count;
        return true;
    }

    // Display table
    void display() const {
        cout << "\nHash Table (size=" << size << ", used=" << count << ")\n";
        cout << "Index | State    | ID    | Name                 | Course               | Year | GPA\n";
        cout << "---------------------------------------------------------------------------------\n";
        for (int i = 0; i < size; ++i) {
            cout << i << "\t";
            if (table[i].state == EMPTY) {
                cout << "EMPTY\n";
            } else if (table[i].state == DELETED) {
                cout << "DELETED\n";
            } else {
                const Student& s = table[i].data;
                cout << "OCCUPIED\t"
                     << s.id << "\t"
                     << (s.name.size() > 20 ? s.name.substr(0,20) : s.name) << "\t"
                     << (s.course.size() > 20 ? s.course.substr(0,20) : s.course) << "\t"
                     << s.year << "\t" << s.gpa << "\n";
            }
        }
    }
};

// --- Input helpers ---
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

// --- main ---
int main() {
    cout << "Student Database Simulation using Mid-Square Hash + Linear Probing\n";
    int tableSize = readInt("Enter hash table size (suggest 7, 11, 13, 17, 19): ");
    HashTable ht(tableSize);

    // Sample assumed data (you can remove if you want empty table)
    vector<Student> sample = {
        {1001, "Alice Kumar", "CSE", 2, 8.6},
        {1002, "Bob Sharma",  "ME",  3, 7.9},
        {1025, "Clara Roy",   "ECE", 1, 9.1},
        {1110, "Daniel Sen",  "CE",  4, 8.0},
        {1203, "Esha Patel",  "IT",  2, 7.8}
    };
    for (const auto& s : sample) ht.insert(s);

    while (true) {
        cout << "\n--- Menu ---\n"
             << "1. Insert / Update student\n"
             << "2. Search student by ID\n"
             << "3. Delete student by ID\n"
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
            Student s;
            s.id = readInt("Enter Student ID: ");
            s.name = readLine("Enter Name: ");
            s.course = readLine("Enter Course: ");
            s.year = readInt("Enter Year (1-4): ");
            s.gpa = readDouble("Enter GPA: ");
            if (ht.insert(s)) cout << "Inserted/Updated successfully.\n";
            else cout << "Insertion failed.\n";
        } else if (choice == 2) {
            int id = readInt("Enter ID to search: ");
            Student* res = ht.search(id);
            if (res) {
                cout << "Found -> ID: " << res->id
                     << ", Name: " << res->name
                     << ", Course: " << res->course
                     << ", Year: " << res->year
                     << ", GPA: " << res->gpa << "\n";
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
This program demonstrates a student database management system using a hash table with MOD hashing and linear probing. It efficiently handles insertion, search, and deletion of student records, showcasing the practical application of hashing techniques in data management. The linear probing method ensures collision resolution, making the system robust for average-case operations.
