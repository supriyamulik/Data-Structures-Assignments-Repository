# Assignment 54  

## Title  
**Store and retrieve student records using roll numbers. Ass 4**  


---

## Theory  
Hash tables are ideal for storing and retrieving records efficiently when a unique key is available, such as student roll numbers. In this implementation, student records are stored in a hash table using separate chaining for collision resolution. Each record is a struct containing roll number (key), name, and marks.

The roll number serves as the hash key, computed using modulo operation to map to an index in the table. Collisions are handled by chaining records in linked lists at each index. This allows multiple students to share the same hash index without data loss.

**Key Operations:**  
- **Insertion:** Compute hash index from roll number, append the student record to the list at that index.  
- **Retrieval (Search):** Compute hash index, traverse the list to find the matching roll number, and display the record if found.  

**Advantages:**  
- Fast average-case lookup (O(1)) for retrieval by roll number.  
- Handles dynamic data with varying numbers of records.  
- Suitable for applications like student management systems where quick access by ID is required.  

**Disadvantages:**  
- Worst-case performance can degrade to O(n) if many collisions occur.  
- Memory overhead for linked lists.  
- Relies on a good hash function to distribute keys evenly.  

This approach demonstrates practical use of hash tables in record management, emphasizing key-based access and collision handling.

---

## Code  
```cpp
#include <iostream>
#include <vector>
#include <list>
using namespace std;

struct Student_sdm {
    int roll_sdm;
    string name_sdm;
    int marks_sdm;
};

class HashTable_sdm {
private:
    int size_sdm;
    vector<list<Student_sdm>> table_sdm;

    int hash_sdm(int key_sdm) {
        return key_sdm % size_sdm;
    }

public:
    HashTable_sdm(int s_sdm) {
        size_sdm = s_sdm;
        table_sdm.resize(size_sdm);
    }

    // Insert a student record
    void insert_sdm(Student_sdm s_sdm) {
        int index_sdm = hash_sdm(s_sdm.roll_sdm);
        table_sdm[index_sdm].push_back(s_sdm);
    }

    // Search student by roll number
    bool search_sdm(int roll_sdm) {
        int index_sdm = hash_sdm(roll_sdm);

        for (auto &st_sdm : table_sdm[index_sdm]) {
            if (st_sdm.roll_sdm == roll_sdm) {
                cout << "\nStudent Found!\n";
                cout << "Roll:  " << st_sdm.roll_sdm << endl;
                cout << "Name:  " << st_sdm.name_sdm << endl;
                cout << "Marks: " << st_sdm.marks_sdm << endl;
                return true;
            }
        }
        return false;
    }
};

int main() {
    HashTable_sdm ht_sdm(10); // hash table of size 10

    int n_sdm;
    cout << "Enter number of students: ";
    cin >> n_sdm;

    // Input student records
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
        Student_sdm s_sdm;
        cout << "\nEnter details for student " << i_sdm + 1 << ":\n";
        cout << "Roll: ";
        cin >> s_sdm.roll_sdm;
        cout << "Name: ";
        cin >> s_sdm.name_sdm;
        cout << "Marks: ";
        cin >> s_sdm.marks_sdm;

        ht_sdm.insert_sdm(s_sdm);
    }

    int rollSearch_sdm;
    cout << "\nEnter roll number to search: ";
    cin >> rollSearch_sdm;

    if (!ht_sdm.search_sdm(rollSearch_sdm))
        cout << "\nStudent record not found!\n";

    return 0;
}
```
---
## Output
![alt text](image.png)

---
## Conclusion  
In this program, we implemented a hash table to store and retrieve student records using roll numbers as keys in C++. Separate chaining handles collisions, allowing efficient insertion and search operations. The system enables quick access to student details by roll number, demonstrating the practical application of hash tables in data management. This approach is scalable for larger datasets and provides a foundation for more complex record-keeping systems.
