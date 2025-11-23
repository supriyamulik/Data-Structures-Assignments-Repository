# Assignment 4  

## Title  
**Implementation of Sparse Matrix using Compact Representation and its Transpose in C++**

---

## Theory  
A **sparse matrix** is a matrix in which most elements are zero. Storing all elements directly wastes memory, so we use **compact representation**, storing only **non-zero elements** with their row and column indices.  

- **Compact Representation:** Store each non-zero element as `(row, column, value)`.  
- **Transpose:** Swap row and column indices in the compact form to get the transpose efficiently without constructing the full matrix.  
- **Dynamic Memory Allocation:** Used to handle matrices of arbitrary size at runtime.

---

## Code  
```cpp
#include <iostream>
#include <cstdlib>
#include <iomanip>
using namespace std;

struct Element_sdm {
    int row_sdm, col_sdm, val_sdm;
};

class SparseMatrix_sdm {
    int rows_sdm, cols_sdm, count_sdm;
    int** mat_sdm;
    Element_sdm* compact_sdm;

public:
    SparseMatrix_sdm(int m, int n) {
        rows_sdm = m;
        cols_sdm = n;
        count_sdm = 0;
        mat_sdm = new int*[rows_sdm];
        for (int i = 0; i < rows_sdm; i++) {
            mat_sdm[i] = new int[cols_sdm];
        }
    }

    void fillRandom_sdm() {
        for (int i = 0; i < rows_sdm; i++) {
            for (int j = 0; j < cols_sdm; j++) {
                int val = rand() % 5;
                mat_sdm[i][j] = val;
                if (val != 0) count_sdm++;
            }
        }
    }

    void displayMatrix_sdm() {
        cout << "\nMatrix (" << rows_sdm << "x" << cols_sdm << "):\n";
        for (int i = 0; i < rows_sdm; i++) {
            for (int j = 0; j < cols_sdm; j++) {
                cout << setw(3) << mat_sdm[i][j];
            }
            cout << endl;
        }
    }

    void toCompact_sdm() {
        compact_sdm = new Element_sdm[count_sdm];
        int k = 0;
        for (int i = 0; i < rows_sdm; i++) {
            for (int j = 0; j < cols_sdm; j++) {
                if (mat_sdm[i][j] != 0) {
                    compact_sdm[k].row_sdm = i;
                    compact_sdm[k].col_sdm = j;
                    compact_sdm[k].val_sdm = mat_sdm[i][j];
                    k++;
                }
            }
        }
    }

    void displayCompact_sdm() {
        cout << "\nCompact Representation:\n";
        cout << setw(5) << "Row" << setw(8) << "Col" << setw(8) << "Val\n";
        for (int i = 0; i < count_sdm; i++) {
            cout << setw(5) << compact_sdm[i].row_sdm
                 << setw(8) << compact_sdm[i].col_sdm
                 << setw(8) << compact_sdm[i].val_sdm << endl;
        }
    }

    void transpose_sdm() {
        cout << "\nTranspose Representation:\n";
        cout << setw(5) << "Row" << setw(8) << "Col" << setw(8) << "Val\n";
        for (int i = 0; i < count_sdm; i++) {
            cout << setw(5) << compact_sdm[i].col_sdm
                 << setw(8) << compact_sdm[i].row_sdm
                 << setw(8) << compact_sdm[i].val_sdm << endl;
        }
    }

    ~SparseMatrix_sdm() {
        for (int i = 0; i < rows_sdm; i++) {
            delete[] mat_sdm[i];
        }
        delete[] mat_sdm;
        delete[] compact_sdm;
    }
};

int main() {
    int m_sdm, n_sdm;
    cout << "Enter matrix size (rows cols): ";
    cin >> m_sdm >> n_sdm;

    SparseMatrix_sdm obj_sdm(m_sdm, n_sdm);

    obj_sdm.fillRandom_sdm();
    obj_sdm.displayMatrix_sdm();

    obj_sdm.toCompact_sdm();
    obj_sdm.displayCompact_sdm();

    obj_sdm.transpose_sdm();

    return 0;
}
```
## Output
![alt text](4.png)
---
## Conclusion

The program demonstrates how a sparse matrix can be stored efficiently using compact representation and how its transpose can be obtained directly from this representation, reducing memory usage compared to a full 2D array.

---