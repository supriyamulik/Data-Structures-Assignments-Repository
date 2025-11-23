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
