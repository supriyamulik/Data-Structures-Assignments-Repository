# Assignment 2  

## Title  
**Construction and Verification of a Magic Square of Order 'n' (Odd & Even) in C++ Using Dynamic Memory Allocation**  

---

## Theory  
A **magic square** is an \(n \times n\) matrix filled with distinct integers from 1 to \(n^2\) such that the sum of elements in every **row**, **column**, and both **main diagonals** is the same. This sum is called the **magic sum**.  

- For **odd-order squares**, the **Siamese method** (placing numbers in a "move up and right" pattern) is commonly used.  
- For **even-order squares**, there are specific algorithms like **Doubly Even** or **Singly Even methods**, but this program currently handles **odd-order magic squares**.  
- **Dynamic memory allocation** allows the program to create arrays of variable size at runtime.  

---

**Magic Sum Formula:** $\text{Magic Sum} = \frac{n(n^2 + 1)}{2}$

---

## Code  
```cpp
#include <iostream>
#include <cstdlib> 
using namespace std;

int main()
{
    int n_sdm;
    cout << "Enter the value of n : ";
    cin >> n_sdm;

    if (n_sdm <= 0 || n_sdm % 2 == 0)
    {
        cout << "The value of n should be a positive odd number" << endl;
        cout << "Exiting.." << endl;
        exit(0);
    }

    // Dynamic allocation of 2D array
    int** magicSquare_sdm = new int*[n_sdm];
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
        magicSquare_sdm[i_sdm] = new int[n_sdm];

    // Initialize all elements to 0
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
        for (int j_sdm = 0; j_sdm < n_sdm; j_sdm++)
            magicSquare_sdm[i_sdm][j_sdm] = 0;

    // Siamese method for odd-order magic square
    int row_sdm = 0, col_sdm = n_sdm / 2;
    for (int num_sdm = 1; num_sdm <= n_sdm * n_sdm; num_sdm++)
    {
        magicSquare_sdm[row_sdm][col_sdm] = num_sdm;

        int nextrow_sdm = row_sdm - 1;
        int nextcol_sdm = col_sdm + 1;

        if (nextrow_sdm < 0) nextrow_sdm = n_sdm - 1;
        if (nextcol_sdm == n_sdm) nextcol_sdm = 0;

        if (magicSquare_sdm[nextrow_sdm][nextcol_sdm] != 0)
        {
            nextrow_sdm = (row_sdm + 1) % n_sdm;
            nextcol_sdm = col_sdm; 
        }

        row_sdm = nextrow_sdm;
        col_sdm = nextcol_sdm;
    }

    // Print magic square
    cout << "\nMagic Square of size " << n_sdm << ":\n";
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
    {
        for (int j_sdm = 0; j_sdm < n_sdm; j_sdm++)
            cout << magicSquare_sdm[i_sdm][j_sdm] << "\t";
        cout << endl;
    }

    cout << "\nMagic Sum = " << n_sdm * (n_sdm * n_sdm + 1) / 2 << endl;

    // Free memory
    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
        delete[] magicSquare_sdm[i_sdm];
    delete[] magicSquare_sdm;

    return 0;
}
```
## Output:

![alt text](2.png)


## Conclusion

The program constructs a magic square of odd order using dynamic memory. All rows, columns, and diagonals sum to the magic sum, demonstrating array manipulation and algorithmic logic in C++.

---