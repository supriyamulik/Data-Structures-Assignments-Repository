#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

struct Student_sdm 
{
    string division_sdm;
    string name_sdm;
    int roll_sdm;
};

int binarySearch_sdm(Student_sdm* arr_sdm, int n_sdm, int targetRoll_sdm) 
{
    int low_sdm = 0, high_sdm = n_sdm - 1;

    while (low_sdm <= high_sdm) 
    {
        int mid_sdm = (low_sdm + high_sdm) / 2;
        if (arr_sdm[mid_sdm].roll_sdm == targetRoll_sdm)
            return mid_sdm;
        else if (arr_sdm[mid_sdm].roll_sdm < targetRoll_sdm)
            low_sdm = mid_sdm + 1;
        else
            high_sdm = mid_sdm - 1;
    }
    return -1;
}

int main() {
    int n_sdm;
    cout << "Enter total students: ";
    cin >> n_sdm;

    Student_sdm* arr_sdm = new Student_sdm[n_sdm];

    string divisions_sdm[] = {"A","B","C"};
    string names_sdm[] = {"ABC","DEF","GHI","JKL","MNO","PQR","XYZ"};

    for (int i = 0; i < n_sdm; i++) 
    {
        arr_sdm[i].division_sdm = divisions_sdm[rand() % 3];
        arr_sdm[i].name_sdm = names_sdm[rand() % 7];
        arr_sdm[i].roll_sdm = (rand() % 50) + 1;
    }

    for (int i = 0; i < n_sdm - 1; i++) 
    {
        for (int j = i + 1; j < n_sdm; j++) 
        {
            if (arr_sdm[i].roll_sdm > arr_sdm[j].roll_sdm)
                swap(arr_sdm[i], arr_sdm[j]);
        }
    }

    cout << "\nStudents:\n";
    for (int i = 0; i < n_sdm; i++) {
        cout << arr_sdm[i].division_sdm << " " << arr_sdm[i].name_sdm << " " << arr_sdm[i].roll_sdm << endl;
    }

    string searchDiv_sdm, searchName_sdm;
    int searchRoll_sdm;
    cout << "\nEnter Division, Name and RollNo to search: ";
    cin >> searchDiv_sdm >> searchName_sdm >> searchRoll_sdm;

    int pos_sdm = binarySearch_sdm(arr_sdm, n_sdm, searchRoll_sdm);

    if (pos_sdm != -1 && arr_sdm[pos_sdm].division_sdm == searchDiv_sdm && arr_sdm[pos_sdm].name_sdm == searchName_sdm) {
        cout << "\nStudent found: "
             << arr_sdm[pos_sdm].division_sdm << " "
             << arr_sdm[pos_sdm].name_sdm << " "
             << arr_sdm[pos_sdm].roll_sdm << endl;
    } 
    else 
    {
        cout << "\nStudent not found.\n";
    }

    delete[] arr_sdm;
    return 0;
}
