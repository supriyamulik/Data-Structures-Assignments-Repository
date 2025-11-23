# Assignment 17

## Title  
**Write a C++ program to perform addition of two polynomials using a singly linked list.**

---

## Theory  

A **Polynomial** is an algebraic expression consisting of terms with **coefficients** and **powers** of a variable.  
A **Singly Linked List** can be used to represent a polynomial, where each **node stores a term**:  
- `coeff` → coefficient of the term  
- `pow` → power of the variable  
- `next` → pointer to the next term  

**Polynomial Addition:**  
- Two polynomials are traversed simultaneously.  
- Terms with the **same power** are added by summing their coefficients.  
- Terms with **different powers** are directly linked to the result list.  
- The resulting polynomial is a new linked list representing the sum.  

**Advantages of Using Linked List for Polynomials:**  
- Dynamic memory allocation (no fixed size needed).  
- Easy insertion/deletion of terms.  
- Efficient handling of sparse polynomials.

---
## Code
```
#include <iostream>
using namespace std;

typedef struct PolyNode_sdm {
    int coeff_sdm;
    int pow_sdm;
    struct PolyNode_sdm* next_sdm;
} PolyNode_sdm;

PolyNode_sdm* createNode_sdm(int coeff_sdm, int pow_sdm) {
    PolyNode_sdm* node_sdm = new PolyNode_sdm;
    node_sdm->coeff_sdm = coeff_sdm;
    node_sdm->pow_sdm = pow_sdm;
    node_sdm->next_sdm = nullptr;
    return node_sdm;
}

void insertTerm_sdm(PolyNode_sdm** poly_sdm, int coeff_sdm, int pow_sdm) {
    PolyNode_sdm* newNode_sdm = createNode_sdm(coeff_sdm, pow_sdm);
    if (*poly_sdm == nullptr) {
        *poly_sdm = newNode_sdm;
        return;
    }
    PolyNode_sdm* temp_sdm = *poly_sdm;
    while (temp_sdm->next_sdm != nullptr) {
        temp_sdm = temp_sdm->next_sdm;
    }
    temp_sdm->next_sdm = newNode_sdm;
}

void display_sdm(PolyNode_sdm* poly_sdm) {
    while (poly_sdm != nullptr) {
        cout << poly_sdm->coeff_sdm << "x^" << poly_sdm->pow_sdm;
        poly_sdm = poly_sdm->next_sdm;
        if (poly_sdm != nullptr) cout << " + ";
    }
    cout << endl;
}

PolyNode_sdm* addPolynomials_sdm(PolyNode_sdm* poly1_sdm, PolyNode_sdm* poly2_sdm) {
    PolyNode_sdm* result_sdm = nullptr;
    PolyNode_sdm** lastPtr_sdm = &result_sdm;

    while (poly1_sdm != nullptr && poly2_sdm != nullptr) {
        if (poly1_sdm->pow_sdm == poly2_sdm->pow_sdm) {
            int sumCoeff_sdm = poly1_sdm->coeff_sdm + poly2_sdm->coeff_sdm;
            if (sumCoeff_sdm != 0)
                insertTerm_sdm(lastPtr_sdm, sumCoeff_sdm, poly1_sdm->pow_sdm);
            poly1_sdm = poly1_sdm->next_sdm;
            poly2_sdm = poly2_sdm->next_sdm;
        }
        else if (poly1_sdm->pow_sdm > poly2_sdm->pow_sdm) {
            insertTerm_sdm(lastPtr_sdm, poly1_sdm->coeff_sdm, poly1_sdm->pow_sdm);
            poly1_sdm = poly1_sdm->next_sdm;
        }
        else {
            insertTerm_sdm(lastPtr_sdm, poly2_sdm->coeff_sdm, poly2_sdm->pow_sdm);
            poly2_sdm = poly2_sdm->next_sdm;
        }
        while (*lastPtr_sdm != nullptr) lastPtr_sdm = &((*lastPtr_sdm)->next_sdm);
    }

    while (poly1_sdm != nullptr) {
        insertTerm_sdm(lastPtr_sdm, poly1_sdm->coeff_sdm, poly1_sdm->pow_sdm);
        poly1_sdm = poly1_sdm->next_sdm;
        while (*lastPtr_sdm != nullptr) lastPtr_sdm = &((*lastPtr_sdm)->next_sdm);
    }

    while (poly2_sdm != nullptr) {
        insertTerm_sdm(lastPtr_sdm, poly2_sdm->coeff_sdm, poly2_sdm->pow_sdm);
        poly2_sdm = poly2_sdm->next_sdm;
        while (*lastPtr_sdm != nullptr) lastPtr_sdm = &((*lastPtr_sdm)->next_sdm);
    }

    return result_sdm;
}

int main() {
    PolyNode_sdm* poly1_sdm = nullptr;
    PolyNode_sdm* poly2_sdm = nullptr;

    insertTerm_sdm(&poly1_sdm, 5, 3);
    insertTerm_sdm(&poly1_sdm, 4, 2);
    insertTerm_sdm(&poly1_sdm, 2, 1);

    insertTerm_sdm(&poly2_sdm, 3, 3);
    insertTerm_sdm(&poly2_sdm, 2, 1);
    insertTerm_sdm(&poly2_sdm, 6, 0);

    cout << "Polynomial 1: ";
    display_sdm(poly1_sdm);

    cout << "Polynomial 2: ";
    display_sdm(poly2_sdm);

    PolyNode_sdm* sum_sdm = addPolynomials_sdm(poly1_sdm, poly2_sdm);

    cout << "Resultant Polynomial: ";
    display_sdm(sum_sdm);

    return 0;
}

```
## Output
![alt text](image.png)
## Conclusion  

This program demonstrates how to represent polynomials using a singly linked list and perform addition efficiently.  
It highlights the flexibility of linked lists in handling dynamic algebraic expressions and combining terms with the same power.
