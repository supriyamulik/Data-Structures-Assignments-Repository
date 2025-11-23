# Assignment 4  

## Title  
**Implementation of Bubble Sort and Quick Sort on Student Structure using Roll Number as Key in C++**  

---

## Theory  
Sorting is a fundamental operation in data structures and algorithms. Here, we apply **Bubble Sort** and **Quick Sort** to a 1D array of **Student structure**, where each student has a **name, roll number, and marks**. The key for sorting is the **roll number**.  

- **Bubble Sort:**  
  A simple comparison-based sorting algorithm. Adjacent elements are repeatedly compared, and if they are in the wrong order, they are swapped. The process continues until the array is sorted.  
  - *Time Complexity:* O(n²)  
  - *Space Complexity:* O(1)  

- **Quick Sort:**  
  A divide-and-conquer algorithm. It selects a **pivot**, partitions the array into two parts (elements smaller than pivot and elements larger than pivot), and recursively sorts each part.  
  - *Time Complexity:* O(n log n) on average, O(n²) in the worst case  
  - *Space Complexity:* O(log n) due to recursion  

- **Swap Count:**  
  To compare the efficiency of sorting algorithms, we count the number of swaps performed by each algorithm.  

---

## Algorithm  

### Bubble Sort Algorithm  
1. Start with an array of `n` students.  
2. Repeat for `i = 0` to `n-2`:  
   - For `j = 0` to `n-i-2`:  
     - Compare roll numbers of `arr[j]` and `arr[j+1]`.  
     - If `arr[j].roll > arr[j+1].roll`, swap them and increment swap counter.  
3. Repeat steps until the array is sorted.  
4. Display sorted list and number of swaps.  

---

### Quick Sort Algorithm  
1. Choose a pivot element (last element of the array).  
2. Partition the array:  
   - Place all elements with roll number ≤ pivot to the left.  
   - Place all elements with roll number > pivot to the right.  
   - Count swaps whenever two students are exchanged.  
3. Recursively apply Quick Sort to:  
   - Left subarray (elements before pivot).  
   - Right subarray (elements after pivot).  
4. Continue until the base case (`low >= high`).  
5. Display sorted list and number of swaps.  

---

## Code  
```cpp
#include <iostream>
#include <cstdlib>
#include <string>
using namespace std;

// Structure for Student
struct Student_sdm {
    string studname_sdm;
    unsigned int studRoll_sdm;
    float studMarks_sdm;
};

// Swap Function
void swap_sdm(Student_sdm &a_sdm, Student_sdm &b_sdm, int &count_sdm) {
    Student_sdm temp_sdm = a_sdm;
    a_sdm = b_sdm;
    b_sdm = temp_sdm;
    count_sdm++;
}

// Bubble Sort
int bubbleSort_sdm(Student_sdm* arr_sdm, int n_sdm) {
    int swapCount_sdm = 0;
    for (int i = 0; i < n_sdm - 1; i++) {
        for (int j = 0; j < n_sdm - i - 1; j++) {
            if (arr_sdm[j].studRoll_sdm > arr_sdm[j + 1].studRoll_sdm) {
                swap_sdm(arr_sdm[j], arr_sdm[j + 1], swapCount_sdm);
            }
        }
    }
    return swapCount_sdm;
}

// Partition function for Quick Sort
int partition_sdm(Student_sdm* arr_sdm, int low_sdm, int high_sdm, int &swapCount_sdm) {
    int pivot_sdm = arr_sdm[high_sdm].studRoll_sdm;
    int i_sdm = low_sdm - 1;

    for (int j = low_sdm; j < high_sdm; j++) {
        if (arr_sdm[j].studRoll_sdm <= pivot_sdm) {
            i_sdm++;
            swap_sdm(arr_sdm[i_sdm], arr_sdm[j], swapCount_sdm);
        }
    }
    swap_sdm(arr_sdm[i_sdm + 1], arr_sdm[high_sdm], swapCount_sdm);
    return i_sdm + 1;
}

// Quick Sort
void quickSort_sdm(Student_sdm* arr_sdm, int low_sdm, int high_sdm, int &swapCount_sdm) {
    if (low_sdm < high_sdm) {
        int pi_sdm = partition_sdm(arr_sdm, low_sdm, high_sdm, swapCount_sdm);
        quickSort_sdm(arr_sdm, low_sdm, pi_sdm - 1, swapCount_sdm);
        quickSort_sdm(arr_sdm, pi_sdm + 1, high_sdm, swapCount_sdm);
    }
}

// Display Students
void display_sdm(Student_sdm* arr_sdm, int n_sdm) {
    cout << "\nRoll\tName\tMarks\n";
    for (int i = 0; i < n_sdm; i++) {
        cout << arr_sdm[i].studRoll_sdm << "\t" 
             << arr_sdm[i].studname_sdm << "\t" 
             << arr_sdm[i].studMarks_sdm << endl;
    }
}

int main() {
    int no_sdm, choice_sdm;
    cout << "Enter the total number of students: ";
    cin >> no_sdm;

    Student_sdm* stud_sdm = new Student_sdm[no_sdm];
    string names_sdm[] = {"ABC","DEF","GHI","JKL","MNO","PQR","XYZ"};

    // Assign Random student data
    for (int i = 0; i < no_sdm; i++) {
        stud_sdm[i].studMarks_sdm = rand() % 101;
        stud_sdm[i].studname_sdm = names_sdm[rand() % 7];
        stud_sdm[i].studRoll_sdm = (rand() % 50) + 1;
    }

    do {
        cout << "\n------ MENU ------\n";
        cout << "1. Display Students\n";
        cout << "2. Bubble Sort\n";
        cout << "3. Quick Sort\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice_sdm;

        if (choice_sdm == 1) {
            display_sdm(stud_sdm, no_sdm);
        }
        else if (choice_sdm == 2) {
            Student_sdm* bubbleArr_sdm = new Student_sdm[no_sdm];
            for (int i = 0; i < no_sdm; i++) 
                bubbleArr_sdm[i] = stud_sdm[i];

            int bubbleSwaps_sdm = bubbleSort_sdm(bubbleArr_sdm, no_sdm);
            cout << "\nAfter Bubble Sort:\n";
            display_sdm(bubbleArr_sdm, no_sdm);
            cout << "Number of swaps (Bubble Sort): " << bubbleSwaps_sdm << endl;

            delete[] bubbleArr_sdm;
        }
        else if (choice_sdm == 3) {
            Student_sdm* quickArr_sdm = new Student_sdm[no_sdm];
            for (int i = 0; i < no_sdm; i++) 
                quickArr_sdm[i] = stud_sdm[i];

            int quickSwaps_sdm = 0;
            quickSort_sdm(quickArr_sdm, 0, no_sdm - 1, quickSwaps_sdm);
            cout << "\nAfter Quick Sort:\n";
            display_sdm(quickArr_sdm, no_sdm);
            cout << "Number of swaps (Quick Sort): " << quickSwaps_sdm << endl;

            delete[] quickArr_sdm;
        }

    } while (choice_sdm != 4);

    delete[] stud_sdm;
    return 0;
}
```
---
## Output 

![alt text](7(1).png)
![alt text](7(2).png)
---


## Conclusion

Bubble Sort is simple but inefficient for large datasets due to its **O(n²)** complexity, while Quick Sort is much faster with an average complexity of **O(n log n)**.  The swap count comparison clearly shows Quick Sort’s efficiency over Bubble Sort in practice.  

---