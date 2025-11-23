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

    // Dynamically allocate the memory
    int** A_sdm = createMatrix_sdm(m, n);
    int** B_sdm = createMatrix_sdm(n, p);
    int** C1_sdm = createMatrix_sdm(m, p);
    int** C2_sdm = createMatrix_sdm(m, p);

    // Fill with values
    fillMatrix_sdm(A_sdm, m, n);
    fillMatrix_sdm(B_sdm, n, p);


    for (int i = 0; i < m; i++) {
        for (int j = 0; j < p; j++) {
            C1_sdm[i][j] = C2_sdm[i][j] = 0;
        }
    }

    cout << "\nMatrix A:\n";
    printMatrix_sdm(A_sdm, m, n);

    cout << "\nMatrix B:\n";
    printMatrix_sdm(B_sdm, n, p);


    multiplyRowMajor_sdm(A_sdm, B_sdm, C1_sdm, m, n, p);

    multiplyColumnMajor_sdm(A_sdm, B_sdm, C2_sdm, m, n, p);

    cout << "\nResult using Row-Major Access :\n";
    printMatrix_sdm(C1_sdm, m, p);

    cout << "\nResult using Column-Major Access :\n";
    printMatrix_sdm(C2_sdm, m, p);

    // Free memory
    freeMatrix_sdm(A_sdm, m);
    freeMatrix_sdm(B_sdm, n);
    freeMatrix_sdm(C1_sdm, m);
    freeMatrix_sdm(C2_sdm, m);

    return 0;
}
