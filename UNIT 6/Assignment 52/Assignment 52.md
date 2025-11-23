# Assignment 52  

## Title  
**2 Implement collision handling using separate chaining.**  


---

## Theory  
Separate chaining is a collision resolution technique in hash tables where each bucket (index) in the hash table contains a linked list of keys that hash to the same value. When a collision occurs (i.e., two keys produce the same hash index), the new key is simply appended to the linked list at that index, rather than probing for another slot in the array.

This method contrasts with open addressing techniques like linear probing, where collisions are resolved by finding alternative positions within the same array. In separate chaining, the hash table is an array of linked lists, allowing multiple keys to occupy the same index without overwriting existing entries.

**How it Works:**  
- Compute the hash index for the key.  
- Traverse the linked list at that index to check for the key (for search or insert).  
- For insertion: If the key is not present, add it to the end of the list.  
- For deletion: Remove the key from the list if found.  
- For search: Scan the list until the key is found or the end is reached.

**Advantages:**  
- No clustering issues as in linear probing; performance remains consistent even with high load factors.  
- Simple to implement and understand.  
- Can handle deletions easily without affecting other keys.  
- Suitable for dynamic data where the number of keys varies significantly.

**Disadvantages:**  
- Requires additional memory for pointers in linked lists, which can be inefficient for small tables.  
- Worst-case time complexity for operations can degrade to O(n) if all keys hash to the same index (poor hash function).  
- Cache performance may be worse due to non-contiguous memory access in linked lists.

Separate chaining is particularly effective when the hash function distributes keys evenly and when memory overhead is acceptable. It is commonly used in standard library implementations like std::unordered_map in C++.

---

## Code  
```cpp
#include <iostream>
#include <vector>
#include <list>

using namespace std;

class HashTable_sdm {
private:
    int capacity_sdm;
    vector<list<int>> table_sdm;  // each index stores a linked list

    int hash_sdm(int key_sdm) {
        return key_sdm % capacity_sdm;
    }

public:
    HashTable_sdm(int size_sdm) {
        capacity_sdm = size_sdm;
        table_sdm.resize(size_sdm);
    }

    // Insert key
    void insert_sdm(int key_sdm) {
        int index_sdm = hash_sdm(key_sdm);
        table_sdm[index_sdm].push_back(key_sdm);
    }

    // Search key
    bool search_sdm(int key_sdm) {
        int index_sdm = hash_sdm(key_sdm);
        for (int x_sdm : table_sdm[index_sdm]) {
            if (x_sdm == key_sdm) return true;
        }
        return false;
    }

    // Delete key
    bool remove_sdm(int key_sdm) {
        int index_sdm = hash_sdm(key_sdm);
        auto &chain_sdm = table_sdm[index_sdm];

        for (auto it_sdm = chain_sdm.begin(); it_sdm != chain_sdm.end(); it_sdm++) {
            if (*it_sdm == key_sdm) {
                chain_sdm.erase(it_sdm);
                return true;
            }
        }
        return false;
    }

    // Display table
    void display_sdm() {
        for (int i_sdm = 0; i_sdm < capacity_sdm; i_sdm++) {
            cout << i_sdm << " --> ";
            for (int x_sdm : table_sdm[i_sdm]) {
                cout << x_sdm << " ";
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable_sdm ht_sdm(7);

    ht_sdm.insert_sdm(10);
    ht_sdm.insert_sdm(20);
    ht_sdm.insert_sdm(5);
    ht_sdm.insert_sdm(15);
    ht_sdm.insert_sdm(7);
    ht_sdm.insert_sdm(33);      // causes collision with 33 % 7 = 5

    cout << "Hash Table:\n";
    ht_sdm.display_sdm();

    cout << "\nSearch 15: " 
         << (ht_sdm.search_sdm(15) ? "Found" : "Not Found") << endl;

    cout << "Remove 20: "
         << (ht_sdm.remove_sdm(20) ? "Removed" : "Not Found") << endl;

    cout << "\nHash Table after deletion:\n";
    ht_sdm.display_sdm();

    return 0;
}
```
---
## Output
![alt text](image.png)

---
## Conclusion  
In this program, we implemented a hash table using separate chaining for collision resolution in C++. Each bucket in the hash table is a linked list, allowing multiple keys to be stored at the same index without conflicts. This approach provides efficient handling of collisions, with average-case O(1) performance for insert, search, and delete operations, assuming a good hash function. Separate chaining is robust against clustering and is ideal for scenarios with variable load factors, though it incurs additional memory overhead for list pointers.
