# Assignment 53  

## Title  
**Implement collision resolution using linked lists.**  


---

## Theory  
Collision resolution using linked lists is a manual implementation of separate chaining, where each bucket in the hash table is a linked list. Instead of using standard library containers like std::list, this approach defines a custom Node class to build the linked lists dynamically.

When a collision occurs (multiple keys hash to the same index), the new key is inserted into the linked list at that index. This allows unlimited keys per bucket without resizing the array, as long as memory permits.

**How it Works:**  
- Each index in the hash table array points to the head of a linked list (or nullptr if empty).  
- Insertion: Create a new node and insert it at the beginning of the list for simplicity (O(1) time).  
- Search: Traverse the list at the hashed index until the key is found or the end is reached.  
- Deletion: Traverse the list, find the node, and unlink it, then deallocate memory.  

**Advantages:**  
- Handles collisions gracefully without clustering.  
- No fixed limit on the number of keys per bucket.  
- Memory is allocated dynamically as needed.  
- Easy to implement with basic pointer operations.  

**Disadvantages:**  
- Additional memory overhead for node pointers and dynamic allocation/deallocation.  
- Potential for memory leaks if not managed properly.  
- Worst-case performance degrades if many keys collide (poor hash function).  
- Cache inefficiency due to scattered memory access.  

This method is educational for understanding low-level data structures and is similar to how hash tables were implemented before standard libraries provided built-in support. It emphasizes manual memory management in C++.

---

## Code  
```cpp
#include <iostream>
using namespace std;

// Node for linked list
class Node_sdm {
public:
    int data_sdm;
    Node_sdm* next_sdm;

    Node_sdm(int value_sdm) {
        data_sdm = value_sdm;
        next_sdm = nullptr;
    }
};

class HashTable_sdm {
private:
    int size_sdm;
    Node_sdm** table_sdm;   // array of linked list heads

    int hash_sdm(int key_sdm) {
        return key_sdm % size_sdm;
    }

public:
    HashTable_sdm(int s_sdm) {
        size_sdm = s_sdm;
        table_sdm = new Node_sdm*[size_sdm];
        for (int i_sdm = 0; i_sdm < size_sdm; i_sdm++)
            table_sdm[i_sdm] = nullptr;  // initialize all lists as empty
    }

    // Insert key into hash table
    void insert_sdm(int key_sdm) {
        int index_sdm = hash_sdm(key_sdm);
        Node_sdm* newNode_sdm = new Node_sdm(key_sdm);

        // Insert at beginning of linked list
        newNode_sdm->next_sdm = table_sdm[index_sdm];
        table_sdm[index_sdm] = newNode_sdm;
    }

    // Search key in hash table
    bool search_sdm(int key_sdm) {
        int index_sdm = hash_sdm(key_sdm);
        Node_sdm* temp_sdm = table_sdm[index_sdm];

        while (temp_sdm != nullptr) {
            if (temp_sdm->data_sdm == key_sdm)
                return true;
            temp_sdm = temp_sdm->next_sdm;
        }
        return false;
    }

    // Delete key from hash table
    bool remove_sdm(int key_sdm) {
        int index_sdm = hash_sdm(key_sdm);
        Node_sdm* temp_sdm = table_sdm[index_sdm];
        Node_sdm* prev_sdm = nullptr;

        while (temp_sdm != nullptr) {
            if (temp_sdm->data_sdm == key_sdm) {
                if (prev_sdm == nullptr)
                    table_sdm[index_sdm] = temp_sdm->next_sdm;  // delete first node
                else
                    prev_sdm->next_sdm = temp_sdm->next_sdm;

                delete temp_sdm;
                return true;
            }
            prev_sdm = temp_sdm;
            temp_sdm = temp_sdm->next_sdm;
        }
        return false;
    }

    // Display hash table
    void display_sdm() {
        for (int i_sdm = 0; i_sdm < size_sdm; i_sdm++) {
            cout << i_sdm << " --> ";
            Node_sdm* temp_sdm = table_sdm[i_sdm];
            while (temp_sdm != nullptr) {
                cout << temp_sdm->data_sdm << " ";
                temp_sdm = temp_sdm->next_sdm;
            }
            cout << "\n";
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
    ht_sdm.insert_sdm(33);  // collision happens here

    cout << "Hash Table:\n";
    ht_sdm.display_sdm();

    cout << "\nSearching 15: " 
         << (ht_sdm.search_sdm(15) ? "Found" : "Not Found") << endl;

    cout << "\nDeleting 20: "
         << (ht_sdm.remove_sdm(20) ? "Deleted" : "Not Found") << endl;

    cout << "\nHash Table After Deletion:\n";
    ht_sdm.display_sdm();

    return 0;
}
```
---
## Output
![alt text](image.png)

---
## Conclusion  
In this program, we implemented a hash table with collision resolution using manually managed linked lists in C++. Each bucket is a linked list built from a custom Node class, allowing multiple keys to coexist at the same index. This approach demonstrates low-level memory management and provides efficient collision handling, with average-case O(1) operations assuming uniform hashing. It is particularly useful for educational purposes to understand pointer-based data structures, though it requires careful handling to avoid memory leaks.
