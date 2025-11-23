# Assignment 3  

## Title  
**Implementation of Matrix Multiplication and Analysis of Row-Major vs Column-Major Access in C++**

---

## Theory  
Matrix multiplication is a fundamental operation in scientific computing where two matrices \(A_{m \times n}\) and \(B_{n \times p}\) are multiplied to produce a matrix \(C_{m \times p}\).  

- **Row-Major Access:** Traverses the matrices by rows first, which aligns with C++’s row-major memory layout and improves cache performance.  
- **Column-Major Access:** Traverses columns first, which can be less cache-friendly in C++, leading to slower performance.  

By comparing row-major and column-major multiplications, we can understand how **memory layout and access patterns** affect computational efficiency.

---
### Example Matrix (3×3)
|     | 0 | 1 | 2 |
|-----|---|---|---|
| 0   | 1 | 2 | 3 |
| 1   | 4 | 5 | 6 |
| 2   | 7 | 8 | 9 |

---

### Row-Major Access Order
Traverse **row by row** (left to right):

| Step | Element Accessed | Memory Index |
|------|-----------------|--------------|
| 1    | 1               | 0            |
| 2    | 2               | 1            |
| 3    | 3               | 2            |
| 4    | 4               | 3            |
| 5    | 5               | 4            |
| 6    | 6               | 5            |
| 7    | 7               | 6            |
| 8    | 8               | 7            |
| 9    | 9               | 8            |

---

### Column-Major Access Order
Traverse **column by column** (top to bottom):

| Step | Element Accessed | Memory Index |
|------|-----------------|--------------|
| 1    | 1               | 0            |
| 2    | 4               | 1            |
| 3    | 7               | 2            |
| 4    | 2               | 3            |
| 5    | 5               | 4            |
| 6    | 8               | 5            |
| 7    | 3               | 6            |
| 8    | 6               | 7            |
| 9    | 9               | 8            |
---

## Code  
```cpp
#include <iostream>
using namespace std;

// Create 
int** createMatrix_sdm(int rows, int cols) {
    int** mat_sdm = new int*[rows];
    for (int i = 0; i < rows; i++) {
        mat_sdm[i] = new int[cols];
    }
    return mat_sdm;
}

// Free 
void freeMatrix_sdm(int** mat_sdm, int rows) {
    for (int i = 0; i < rows; i++) {
        delete[] mat_sdm[i];
    }
    delete[] mat_sdm;
}

// Fill the matrix
void fillMatrix_sdm(int** mat_sdm, int rows, int cols) {
    int val_sdm = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat_sdm[i][j] = val_sdm++;
        }
    }
}

// Print 
void printMatrix_sdm(int** mat_sdm, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << mat_sdm[i][j] << " ";
        }
        cout << endl;
    }
}

// Row-Major Multiplication
void multiplyRowMajor_sdm(int** A_sdm, int** B_sdm, int** C_sdm, int m, int n, int p) {
    for (int i = 0; i < m; i++) {
        for (int k = 0; k < n; k++) {
            for (int j = 0; j < p; j++) {
                C_sdm[i][j] += A_sdm[i][k] * B_sdm[k][j];
            }
        }
    }
}

// Column-Major Multiplication
void multiplyColumnMajor_sdm(int** A_sdm, int** B_sdm, int** C_sdm, int m, int n, int p) {
    for (int j = 0; j < p; j++) {
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < m; i++) {
                C_sdm[i][j] += A_sdm[i][k] * B_sdm[k][j];
            }
        }
    }
}

int main() {
    int m, n, p;

    cout << "Enter number of rows of Matrix A (m): ";
    cin >> m;
    cout << "Enter number of columns of Matrix A / rows of Matrix B (n): ";
    cin >> n;
    cout << "Enter number of columns of Matrix B (p): ";
    cin >> p;

    int** A_sdm = createMatrix_sdm(m, n);
    int** B_sdm = createMatrix_sdm(n, p);
    int** C1_sdm = createMatrix_sdm(m, p);
    int** C2_sdm = createMatrix_sdm(m, p);

    fillMatrix_sdm(A_sdm, m, n);
    fillMatrix_sdm(B_sdm, n, p);

    for (int i = 0; i < m; i++)
        for (int j = 0; j < p; j++)
            C1_sdm[i][j] = C2_sdm[i][j] = 0;

    cout << "\nMatrix A:\n";
    printMatrix_sdm(A_sdm, m, n);

    cout << "\nMatrix B:\n";
    printMatrix_sdm(B_sdm, n, p);

    multiplyRowMajor_sdm(A_sdm, B_sdm, C1_sdm, m, n, p);
    multiplyColumnMajor_sdm(A_sdm, B_sdm, C2_sdm, m, n, p);

    cout << "\nResult using Row-Major Access:\n";
    printMatrix_sdm(C1_sdm, m, p);

    cout << "\nResult using Column-Major Access:\n";
    printMatrix_sdm(C2_sdm, m, p);

    freeMatrix_sdm(A_sdm, m);
    freeMatrix_sdm(B_sdm, n);
    freeMatrix_sdm(C1_sdm, m);
    freeMatrix_sdm(C2_sdm, m);

    return 0;
}

```

## Output

![alt text](3.png)

## Conclusion

The program demonstrates matrix multiplication using both row-major and column-major access. Row-major access aligns with C++ memory layout and is typically more cache-efficient, while column-major access may reduce performance. This highlights how memory access patterns affect computational efficiency.

---