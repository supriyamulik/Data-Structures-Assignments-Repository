#include <iostream>
#include <iomanip>
using namespace std;

struct Element_sdm {
    int row_sdm, col_sdm, val_sdm;
};

class SparseMatrix_sdm {
    int rows_sdm, cols_sdm, count_sdm;
    Element_sdm* compact_sdm;

public:
    SparseMatrix_sdm(int m, int n, int c) {
        rows_sdm = m;
        cols_sdm = n;
        count_sdm = c;
        compact_sdm = new Element_sdm[count_sdm];
    }

    void inputCompact_sdm() {
        cout << "\nEnter triplet form (row col value) for " << count_sdm << " non-zero elements:\n";
        for (int i = 0; i < count_sdm; i++) {
            cin >> compact_sdm[i].row_sdm >> compact_sdm[i].col_sdm >> compact_sdm[i].val_sdm;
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

    void fastTranspose_sdm() {
        Element_sdm* trans_sdm = new Element_sdm[count_sdm];
        int* countCol_sdm = new int[cols_sdm]();   
        int* index_sdm = new int[cols_sdm];

        for (int i = 0; i < count_sdm; i++)
            countCol_sdm[compact_sdm[i].col_sdm]++;

        index_sdm[0] = 0;
        for (int i = 1; i < cols_sdm; i++)
            index_sdm[i] = index_sdm[i - 1] + countCol_sdm[i - 1];

        for (int i = 0; i < count_sdm; i++) {
            int col = compact_sdm[i].col_sdm;
            int pos = index_sdm[col]++;
            trans_sdm[pos].row_sdm = compact_sdm[i].col_sdm;
            trans_sdm[pos].col_sdm = compact_sdm[i].row_sdm;
            trans_sdm[pos].val_sdm = compact_sdm[i].val_sdm;
        }

        cout << "\nFast Transpose Representation:\n";
        cout << setw(5) << "Row" << setw(8) << "Col" << setw(8) << "Val\n";
        for (int i = 0; i < count_sdm; i++) {
            cout << setw(5) << trans_sdm[i].row_sdm
                 << setw(8) << trans_sdm[i].col_sdm
                 << setw(8) << trans_sdm[i].val_sdm << endl;
        }

        delete[] trans_sdm;
        delete[] countCol_sdm;
        delete[] index_sdm;
    }

    ~SparseMatrix_sdm() {
        delete[] compact_sdm;
    }
};

int main() {
    int m_sdm, n_sdm, nz_sdm;
    cout << "Enter matrix size (rows cols): ";
    cin >> m_sdm >> n_sdm;
    cout << "Enter number of non-zero elements: ";
    cin >> nz_sdm;

    SparseMatrix_sdm obj_sdm(m_sdm, n_sdm, nz_sdm);

    obj_sdm.inputCompact_sdm();

    obj_sdm.displayCompact_sdm();

    obj_sdm.fastTranspose_sdm();

    return 0;
}
