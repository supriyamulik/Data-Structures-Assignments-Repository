# Assignment 11

## Title
**Write a program to input marks of n students, sort them in ascending order using Quick Sort without using built-in functions, and find minimum and maximum marks using Divide and Conquer. Analyse pass by pass.**

---

## Algorithm

**Quick Sort Algorithm – Ascending Order**  
- Quick Sort is a **divide-and-conquer** sorting algorithm.  
- Select a **pivot** (last element) and partition the array:  
  - Elements ≤ pivot go to the left  
  - Elements > pivot go to the right  
- Recursively apply Quick Sort on left and right subarrays.  
- Time Complexity:  
  - Best/Average Case: O(n log n)  
  - Worst Case: O(n²)  

**Recursive Min-Max Algorithm**  
- Recursively divide the array into halves.  
- If only one element → return as min and max.  
- If two elements → compare and return min and max.  
- Combine left and right halves’ results to get overall min and max.  

---

## Pseudocode

**Quick Sort (Ascending)**  
- Step 1: If low < high:  
- Step 2: Partition array around pivot, get partition index `pi`  
- Step 3: Display array after partition (pass-by-pass)  
- Step 4: Recursively quicksort left (low to pi-1) and right (pi+1 to high)  

**Recursive Min-Max**  
- Step 1: If one element → min = max = element  
- Step 2: If two elements → compare and assign min and max  
- Step 3: Else divide array into left and right halves  
- Step 4: Recursively find min-max of both halves  
- Step 5: Assign overall min = min(left, right), max = max(left, right)

---

## Code

```cpp
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;


int partition_sdm(int* marks_sdm, int low_sdm, int high_sdm)
{
    int pivot_sdm = marks_sdm[high_sdm];
    int i_sdm = low_sdm - 1;

    for (int j_sdm = low_sdm; j_sdm < high_sdm; j_sdm++)
    {
        if (marks_sdm[j_sdm] <= pivot_sdm)
        {
            i_sdm++;
            swap(marks_sdm[i_sdm], marks_sdm[j_sdm]);
        }
    }
    swap(marks_sdm[i_sdm + 1], marks_sdm[high_sdm]);
    return i_sdm + 1;
}


void quickSort_sdm(int* marks_sdm, int low_sdm, int high_sdm)
{
    if (low_sdm < high_sdm)
    {
        int pi_sdm = partition_sdm(marks_sdm, low_sdm, high_sdm);


        cout << "After partition with pivot " << marks_sdm[pi_sdm] << ": ";
        for (int i_sdm = 0; i_sdm <= high_sdm; i_sdm++)
        {
            cout << marks_sdm[i_sdm] << " ";
        }
        cout << endl;

        quickSort_sdm(marks_sdm, low_sdm, pi_sdm - 1);
        quickSort_sdm(marks_sdm, pi_sdm + 1, high_sdm);
    }
}

void findMinMax_sdm(int* marks_sdm, int low_sdm, int high_sdm, int& min_sdm, int& max_sdm)
{
    if (low_sdm == high_sdm)
    {
        min_sdm = marks_sdm[low_sdm];
        max_sdm = marks_sdm[low_sdm];
        return;
    }

    if (high_sdm == low_sdm + 1)
    {
        if (marks_sdm[low_sdm] < marks_sdm[high_sdm])
        {
            min_sdm = marks_sdm[low_sdm];
            max_sdm = marks_sdm[high_sdm];
        }
        else
        {
            min_sdm = marks_sdm[high_sdm];
            max_sdm = marks_sdm[low_sdm];
        }
        return;
    }

    int mid_sdm = (low_sdm + high_sdm) / 2;
    int minLeft_sdm, maxLeft_sdm, minRight_sdm, maxRight_sdm;

    findMinMax_sdm(marks_sdm, low_sdm, mid_sdm, minLeft_sdm, maxLeft_sdm);
    findMinMax_sdm(marks_sdm, mid_sdm + 1, high_sdm, minRight_sdm, maxRight_sdm);

    min_sdm = (minLeft_sdm < minRight_sdm) ? minLeft_sdm : minRight_sdm;
    max_sdm = (maxLeft_sdm > maxRight_sdm) ? maxLeft_sdm : maxRight_sdm;
}

int main()
{
    srand(time(0));
    int n_sdm;
    cout << "Enter number of students: ";
    cin >> n_sdm;

    int* marks_sdm = new int[n_sdm];

    cout << "Marks of students: ";
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
    {
        marks_sdm[i_sdm] = 50 + rand() % 51;
        cout << marks_sdm[i_sdm] << " ";
    }
    cout << endl;

    cout << "\nSorting using Quick Sort (pass by pass):\n";
    quickSort_sdm(marks_sdm, 0, n_sdm - 1);

    cout << "\nMarks after Quick Sort: ";
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
    {
        cout << marks_sdm[i_sdm] << " ";
    }
    cout << endl;

    int min_sdm, max_sdm;
    findMinMax_sdm(marks_sdm, 0, n_sdm - 1, min_sdm, max_sdm);
    cout << "\nMinimum marks: " << min_sdm << endl;
    cout << "Maximum marks: " << max_sdm << endl;

    delete[] marks_sdm;
    return 0;
}
```
## Output
![alt text](8.png)
---

## Conclusion
The program sorts student marks using Quick Sort and finds minimum and maximum using recursive Divide and Conquer. Pass-by-pass display shows the gradual ordering of the array. Dynamic memory allocation ensures memory efficiency.

---