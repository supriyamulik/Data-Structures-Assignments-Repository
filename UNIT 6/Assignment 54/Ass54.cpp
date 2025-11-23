#include <iostream>
#include <vector>
#include <list>
using namespace std;

struct Student {
    int roll;
    string name;
    int marks;
};

class HashTable {
private:
    int size;
    vector<list<Student>> table;

    int hash(int key) {
        return key % size;
    }

public:
    HashTable(int s) {
        size = s;
        table.resize(size);
    }

    // Insert a student record
    void insert(Student s) {
        int index = hash(s.roll);
        table[index].push_back(s);
    }

    // Search student by roll number
    bool search(int roll) {
        int index = hash(roll);

        for (auto &st : table[index]) {
            if (st.roll == roll) {
                cout << "\nStudent Found!\n";
                cout << "Roll:  " << st.roll << endl;
                cout << "Name:  " << st.name << endl;
                cout << "Marks: " << st.marks << endl;
                return true;
            }
        }
        return false;
    }
};

int main() {
    HashTable ht(10); // hash table of size 10

    int n;
    cout << "Enter number of students: ";
    cin >> n;

    // Input student records
    for (int i = 0; i < n; i++) {
        Student s;
        cout << "\nEnter details for student " << i + 1 << ":\n";
        cout << "Roll: ";
        cin >> s.roll;
        cout << "Name: ";
        cin >> s.name;
        cout << "Marks: ";
        cin >> s.marks;

        ht.insert(s);
    }

    int rollSearch;
    cout << "\nEnter roll number to search: ";
    cin >> rollSearch;

    if (!ht.search(rollSearch))
        cout << "\nStudent record not found!\n";

    return 0;
}
