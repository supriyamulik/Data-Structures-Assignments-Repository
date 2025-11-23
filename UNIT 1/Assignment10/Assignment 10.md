# Assignment 10

## Title  
**Write a program to arrange the list of employees as per the average of their height and weight by using Merge and Selection sorting method. Analyse their time complexities and conclude which algorithm will take less time to sort the list.**

---

## Algorithm  

### 1. Selection Sort Algorithm – Iterative  
**Notes:**  
- Selection Sort is a **simple comparison-based algorithm**.  
- Finds the minimum element from the unsorted part and moves it to the beginning.  
- **Time Complexity:** O(n²)  

**Pseudocode:**  
- Step 1: For i = 0 to n-2  
- Step 2: Set minIndex = i  
- Step 3: For j = i+1 to n-1  
- Step 3.1: If arr[j].avg < arr[minIndex].avg, set minIndex = j  
- Step 4: Swap arr[i] with arr[minIndex]  
- Step 5: Repeat until array is sorted  

---

### 2. Merge Sort Algorithm – Recursive  
**Notes:**  
- Merge Sort is a **divide-and-conquer algorithm**.  
- Divides the array into halves, sorts them recursively, and merges the sorted halves.  
- **Time Complexity:** O(n log n)  

**Pseudocode:**  
- Step 1: If left < right  
- Step 2: mid = (left + right) / 2  
- Step 3: Recursively sort left half (left to mid)  
- Step 4: Recursively sort right half (mid+1 to right)  
- Step 5: Merge the two sorted halves  

---

## C++ Code  

```cpp
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Employee_sdm {
    string name;
    float height;
    float weight;
    float avg; 
};

// Selection Sort
void selectionSort_sdm(Employee_sdm* emp_sdm, int n_sdm) {
    for (int i_sdm = 0; i_sdm < n_sdm - 1; i_sdm++) {
        int minIdx_sdm = i_sdm;
        for (int j_sdm = i_sdm + 1; j_sdm < n_sdm; j_sdm++) {
            if (emp_sdm[j_sdm].avg < emp_sdm[minIdx_sdm].avg)
                minIdx_sdm = j_sdm;
        }
        swap(emp_sdm[i_sdm], emp_sdm[minIdx_sdm]);
    }
}

// Merge Sort
void merge_sdm(Employee_sdm* emp_sdm, int left_sdm, int mid_sdm, int right_sdm) {
    int n1_sdm = mid_sdm - left_sdm + 1;
    int n2_sdm = right_sdm - mid_sdm;

    Employee_sdm* L_sdm = new Employee_sdm[n1_sdm];
    Employee_sdm* R_sdm = new Employee_sdm[n2_sdm];

    for (int i_sdm = 0; i_sdm < n1_sdm; i_sdm++) L_sdm[i_sdm] = emp_sdm[left_sdm + i_sdm];
    for (int j_sdm = 0; j_sdm < n2_sdm; j_sdm++) R_sdm[j_sdm] = emp_sdm[mid_sdm + 1 + j_sdm];

    int i_sdm = 0, j_sdm = 0, k_sdm = left_sdm;
    while (i_sdm < n1_sdm && j_sdm < n2_sdm) {
        if (L_sdm[i_sdm].avg <= R_sdm[j_sdm].avg) emp_sdm[k_sdm++] = L_sdm[i_sdm++];
        else emp_sdm[k_sdm++] = R_sdm[j_sdm++];
    }
    while (i_sdm < n1_sdm) emp_sdm[k_sdm++] = L_sdm[i_sdm++];
    while (j_sdm < n2_sdm) emp_sdm[k_sdm++] = R_sdm[j_sdm++];

    delete[] L_sdm;
    delete[] R_sdm;
}

void mergeSort_sdm(Employee_sdm* emp_sdm, int left_sdm, int right_sdm) {
    if (left_sdm < right_sdm) {
        int mid_sdm = (left_sdm + right_sdm) / 2;
        mergeSort_sdm(emp_sdm, left_sdm, mid_sdm);
        mergeSort_sdm(emp_sdm, mid_sdm + 1, right_sdm);
        merge_sdm(emp_sdm, left_sdm, mid_sdm, right_sdm);
    }
}

void display_sdm(Employee_sdm* emp_sdm, int n_sdm) {
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
        cout << "Name: " << emp_sdm[i_sdm].name
             << " | Height: " << emp_sdm[i_sdm].height
             << " | Weight: " << emp_sdm[i_sdm].weight
             << " | Avg: " << emp_sdm[i_sdm].avg << endl;
    }
    cout << "--------------------------------------\n";
}

int main() {
    srand(time(0));
    int n_sdm;
    cout << "Enter number of employees: ";
    cin >> n_sdm;

    Employee_sdm* emp_sdm = new Employee_sdm[n_sdm];
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
        emp_sdm[i_sdm].name = "Emp" + to_string(i_sdm + 1);
        emp_sdm[i_sdm].height = 150 + rand() % 51;
        emp_sdm[i_sdm].weight = 50 + rand() % 51;
        emp_sdm[i_sdm].avg = (emp_sdm[i_sdm].height + emp_sdm[i_sdm].weight) / 2.0;
    }

    Employee_sdm* empSel_sdm = new Employee_sdm[n_sdm];
    Employee_sdm* empMerge_sdm = new Employee_sdm[n_sdm];
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
        empSel_sdm[i_sdm] = emp_sdm[i_sdm];
        empMerge_sdm[i_sdm] = emp_sdm[i_sdm];
    }

    cout << "\nOriginal List:\n";
    display_sdm(emp_sdm, n_sdm);

    selectionSort_sdm(empSel_sdm, n_sdm);
    cout << "After Selection Sort:\n";
    display_sdm(empSel_sdm, n_sdm);

    mergeSort_sdm(empMerge_sdm, 0, n_sdm - 1);
    cout << "After Merge Sort:\n";
    display_sdm(empMerge_sdm, n_sdm);

    cout << "\n--- Time Complexity Analysis ---\n";
    cout << "Selection Sort: O(n^2)\n";
    cout << "Merge Sort: O(n log n)\n";
    cout << "Conclusion: Merge Sort is faster for large datasets.\n";

    delete[] emp_sdm;
    delete[] empSel_sdm;
    delete[] empMerge_sdm;

    return 0;
}
```
---
## Output
![alt text](10.png)
---
## Conclusion

Selection Sort works well for small datasets but becomes inefficient for larger datasets due to O(n²) complexity. Merge Sort is more efficient for larger datasets with O(n log n) complexity. 

---