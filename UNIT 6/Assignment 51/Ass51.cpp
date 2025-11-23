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