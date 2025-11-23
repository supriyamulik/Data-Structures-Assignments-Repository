# Assignment 51  

## Title  
**Implement a hash table with collision resolution using linear probing. Ass 1**  


---

## Theory  
Hash tables are fundamental data structures that store key-value pairs and enable efficient average-case time complexity for operations like insertion, deletion, and search, typically O(1). They utilize a hash function to map keys to indices in an underlying array, allowing direct access to stored elements.

A hash function is a mathematical function that computes an index (hash value) from a given key. Ideally, it distributes keys uniformly across the array to minimize collisions. However, collisions occur when two different keys produce the same hash index, which is inevitable due to the finite size of the array and the potentially infinite key space.

Collision resolution is crucial for handling such conflicts. Common techniques include separate chaining (using linked lists at each index) and open addressing (probing for alternative slots in the same array). Linear probing is a simple open addressing method where, upon encountering a collision, the algorithm linearly searches for the next available slot by incrementing the index (wrapping around using modulo operation) until an empty slot is found.

In this implementation, we build a hash table using linear probing for collision resolution. The table supports core operations: insert (adds a key if not present), search (finds the index of a key), and remove (marks a slot as deleted to maintain probing integrity). Deleted slots are marked separately to avoid breaking the probe sequence for subsequent searches.

**Advantages of Linear Probing:**  
- Simple to implement and understand.  
- Good cache performance due to contiguous memory access.  
- No additional data structures like linked lists are needed.

**Disadvantages:**  
- Primary clustering: Consecutive occupied slots can form clusters, increasing probe lengths and degrading performance.  
- Deletion handling requires careful marking to prevent search failures.  
- Worst-case time complexity can degrade to O(n) if the table becomes highly clustered.

This approach is suitable for scenarios where memory is constrained and simplicity is prioritized over advanced collision resolution methods like quadratic probing or double hashing.

---

## Code  
```cpp
#include <iostream>
#include <vector>

using namespace std;

class HashTable_sdm {
private:
    vector<int> table_sdm;
    int capacity_sdm;
    const int EMPTY_sdm = -1;   // marks an unused slot
    const int DELETED_sdm = -2; // marks a previously used but deleted slot

    int hash_sdm(int key_sdm) const {
        return key_sdm % capacity_sdm;
    }

public:
    HashTable_sdm(int size_sdm) : capacity_sdm(size_sdm), table_sdm(size_sdm, EMPTY_sdm) {}

    // Insert key into hash table using linear probing
    bool insert_sdm(int key_sdm) {
        int idx_sdm = hash_sdm(key_sdm);
        int start_sdm = idx_sdm;
        do {
            if (table_sdm[idx_sdm] == EMPTY_sdm || table_sdm[idx_sdm] == DELETED_sdm) {
                table_sdm[idx_sdm] = key_sdm;
                return true;
            }
            // If key already present, don't insert duplicate
            if (table_sdm[idx_sdm] == key_sdm) return false;
            idx_sdm = (idx_sdm + 1) % capacity_sdm;
        } while (idx_sdm != start_sdm);

        // Table full
        return false;
    }

    // Search for key; returns index if found, -1 otherwise
    int search_sdm(int key_sdm) const {
        int idx_sdm = hash_sdm(key_sdm);
        int start_sdm = idx_sdm;
        do {
            if (table_sdm[idx_sdm] == EMPTY_sdm) return -1; // empty slot -> not found
            if (table_sdm[idx_sdm] == key_sdm) return idx_sdm;
            idx_sdm = (idx_sdm + 1) % capacity_sdm;
        } while (idx_sdm != start_sdm);
        return -1;
    }

    // Remove key (mark as DELETED). Returns true if removed.
    bool remove_sdm(int key_sdm) {
        int idx_sdm = search_sdm(key_sdm);
        if (idx_sdm == -1) return false;
        table_sdm[idx_sdm] = DELETED_sdm;
        return true;
    }

    void display_sdm() const {
        cout << "Hash Table (index : value)\n";
        for (int i_sdm = 0; i_sdm < capacity_sdm; ++i_sdm) {
            cout << i_sdm << " : ";
            if (table_sdm[i_sdm] == EMPTY_sdm) cout << "EMPTY";
            else if (table_sdm[i_sdm] == DELETED_sdm) cout << "DELETED";
            else cout << table_sdm[i_sdm];
            cout << '\n';
        }
    }
};

int main() {
    HashTable_sdm ht_sdm(7); // small size to demonstrate collisions

    cout << "Inserting: 10, 20, 5, 15, 7, 33\n";
    ht_sdm.insert_sdm(10);
    ht_sdm.insert_sdm(20);
    ht_sdm.insert_sdm(5);
    ht_sdm.insert_sdm(15);
    ht_sdm.insert_sdm(7);
    ht_sdm.insert_sdm(33); // will cause collisions and use linear probing

    ht_sdm.display_sdm();

    cout << "\nSearch 15: ";
    int pos_sdm = ht_sdm.search_sdm(15);
    if (pos_sdm != -1) cout << "Found at index " << pos_sdm << '\n';
    else cout << "Not found\n";

    cout << "Removing 20\n";
    if (ht_sdm.remove_sdm(20)) cout << "20 removed\n";
    else cout << "20 not found\n";

    cout << "\nTable after removal:\n";
    ht_sdm.display_sdm();

    cout << "\nInsert 20 again\n";
    ht_sdm.insert_sdm(20);

    cout << "\nFinal table:\n";
    ht_sdm.display_sdm();

    return 0;
}
```
---
## Output
![alt text](image.png)

---
## Conclusion  
In this program, we implemented a hash table with collision resolution using linear probing in C++. The implementation demonstrates efficient insertion, search, and deletion operations while handling collisions through linear probing. This approach provides a balance between simplicity and performance, making it suitable for various applications requiring fast key-based access. The use of linear probing ensures that the hash table remains compact and cache-friendly, though it may suffer from clustering in high-load scenarios.
