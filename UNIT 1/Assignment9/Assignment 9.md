# Assignment 9

## Title
**Write a program using Bubble Sort algorithm to assign roll numbers to students based on their previous year marks. The topper gets Roll No. 1. Analyse the sorting algorithm pass by pass. Use dynamic memory allocation.**

---

## Algorithm

**Title:** Bubble Sort Algorithm – Descending Order  
**Notes:**  
- Bubble Sort is a **simple comparison-based sorting algorithm**.  
- It repeatedly compares **adjacent elements** and swaps them if they are in the wrong order.  
- Here, we sort in **descending order** so that the highest marks come first.  
- After sorting, **roll numbers are reassigned**: topper = roll 1, next highest = roll 2, etc.  
- **Time Complexity:**  
  - Best Case: O(n) (already sorted)  
  - Worst/Average Case: O(n²)

---

## Pseudocode

- Step 1: Input number of students `n`  
- Step 2: Dynamically allocate arrays `marks[n]` and `roll[n]`  
- Step 3: Assign random marks to `marks` array, temporary roll numbers sequentially  
- Step 4: Perform Bubble Sort in descending order:
  - Repeat for pass = 1 to n-1:
    - For i = 0 to n-pass-1:
      - If `marks[i] < marks[i+1]`, swap `marks[i]` and `marks[i+1]`  
    - Display marks after each pass
- Step 5: Reassign roll numbers sequentially according to sorted marks  
- Step 6: Display final sorted list (Marks -> Roll No)  
- Step 7: Free dynamically allocated memory  

---

## Code

```cpp
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    srand(time(0)); // seed for randomness
    int n_sdm;
    cout << "Enter number of students: ";
    cin >> n_sdm;

    // Dynamic memory allocation
    int* marks_sdm = new int[n_sdm];
    int* roll_sdm = new int[n_sdm];

    // Assign random marks
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
        marks_sdm[i_sdm] = 50 + rand() % 51; // marks between 50–100
        roll_sdm[i_sdm] = i_sdm + 1;         // temporary roll numbers
    }

    cout << "\nAssigning roll numbers using Bubble Sort (Topper = Roll 1)\n";

    // Bubble Sort in descending order
    for (int pass_sdm = 1; pass_sdm < n_sdm; pass_sdm++) {
        bool swapped_sdm = false;
        for (int i_sdm = 0; i_sdm < n_sdm - pass_sdm; i_sdm++) {
            if (marks_sdm[i_sdm] < marks_sdm[i_sdm + 1]) {
                swap(marks_sdm[i_sdm], marks_sdm[i_sdm + 1]);
                swapped_sdm = true;
            }
        }

        // Display array after each pass
        cout << "After pass " << pass_sdm << ": ";
        for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
            cout << marks_sdm[i_sdm] << " ";
        cout << endl;

        if (!swapped_sdm) break; // Stop if no swaps
    }

    // Reassign roll numbers according to sorted marks
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
        roll_sdm[i_sdm] = i_sdm + 1; // topper = roll 1

    // Final sorted list with correct roll numbers
    cout << "\nFinal sorted list (Marks -> Roll No):\n";
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
        cout << "Marks: " << marks_sdm[i_sdm] << " -> Roll No: " << roll_sdm[i_sdm] << endl;

    // Free dynamically allocated memory
    delete[] marks_sdm;
    delete[] roll_sdm;

    return 0;
}
```
---
## Output

![alt text](9.png)

---

## Conclusion
The program sorts students’ marks in descending order and assigns roll numbers accordingly, ensuring the topper gets roll 1. Pass-by-pass analysis shows how Bubble Sort gradually orders the array. Although simple, Bubble Sort has O(n²) time complexity, making it less efficient for large datasets.