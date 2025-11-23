#include <iostream>
#include <string>
#include <list>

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

    int hashFunction_sdm(int key_sdm) {
        return key_sdm % size_sdm;  // Use modulo for better distribution
    }

public:
    HashTable_sdm(int s_sdm) {
        size_sdm = s_sdm;
        table_sdm = new list<Faculty_sdm>[size_sdm];
    }

    ~HashTable_sdm() {
        delete[] table_sdm;
    }

    void insert_sdm(Faculty_sdm f_sdm) {
        int key_sdm = f_sdm.id_sdm;
        int index_sdm = hashFunction_sdm(key_sdm);
        table_sdm[index_sdm].push_back(f_sdm);
    }

    Faculty_sdm* search_sdm(int id_sdm) {
        int index_sdm = hashFunction_sdm(id_sdm);
        for (auto& f_sdm : table_sdm[index_sdm]) {
            if (f_sdm.id_sdm == id_sdm) {
                return &f_sdm;
            }
        }
        return nullptr;
    }
};

int main() {
    HashTable_sdm ht_sdm(10);

    int n;
    cout << "Enter number of faculty records to insert: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Faculty_sdm f;

        cout << "\nEnter Faculty ID: ";
        cin >> f.id_sdm;

        cin.ignore(); // Clear buffer

        cout << "Enter Faculty Name: ";
        getline(cin, f.name_sdm);

        cout << "Enter Faculty Department: ";
        getline(cin, f.department_sdm);

        ht_sdm.insert_sdm(f);
    }

    int searchId;
    cout << "\nEnter Faculty ID to search: ";
    cin >> searchId;

    Faculty_sdm* found_sdm = ht_sdm.search_sdm(searchId);

    if (found_sdm != nullptr) {
        cout << "\nFound: "
             << "ID=" << found_sdm->id_sdm
             << ", Name=" << found_sdm->name_sdm
             << ", Dept=" << found_sdm->department_sdm << endl;
    } else {
        cout << "Faculty not found." << endl;
    }

    return 0;
}
