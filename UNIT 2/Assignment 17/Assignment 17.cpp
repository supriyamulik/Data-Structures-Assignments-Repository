#include <iostream>
using namespace std;

typedef struct PolyNode {
    int coeff;            // coefficient
    int pow;              // exponent
    struct PolyNode* next;
} PolyNode;

// Function to create a new node
PolyNode* createNode(int coeff, int pow) {
    PolyNode* node = new PolyNode;
    node->coeff = coeff;
    node->pow = pow;
    node->next = nullptr;
    return node;
}

// Function to insert a new term at the end
void insertTerm(PolyNode** poly, int coeff, int pow) {
    PolyNode* newNode = createNode(coeff, pow);
    if (*poly == nullptr) {
        *poly = newNode;
        return;
    }
    PolyNode* temp = *poly;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Function to display the polynomial
void display(PolyNode* poly) {
    while (poly != nullptr) {
        cout << poly->coeff << "x^" << poly->pow;
        poly = poly->next;
        if (poly != nullptr) cout << " + ";
    }
    cout << endl;
}

// Function to add two polynomials
PolyNode* addPolynomials(PolyNode* poly1, PolyNode* poly2) {
    PolyNode* result = nullptr;
    PolyNode** lastPtr = &result;

    while (poly1 != nullptr && poly2 != nullptr) {
        if (poly1->pow == poly2->pow) {
            int sumCoeff = poly1->coeff + poly2->coeff;
            if (sumCoeff != 0) // avoid zero coefficient terms
                insertTerm(lastPtr, sumCoeff, poly1->pow);
            poly1 = poly1->next;
            poly2 = poly2->next;
        }
        else if (poly1->pow > poly2->pow) {
            insertTerm(lastPtr, poly1->coeff, poly1->pow);
            poly1 = poly1->next;
        }
        else {
            insertTerm(lastPtr, poly2->coeff, poly2->pow);
            poly2 = poly2->next;
        }
        // move to the last term
        while (*lastPtr != nullptr) lastPtr = &((*lastPtr)->next);
    }

    // If poly1 has remaining terms
    while (poly1 != nullptr) {
        insertTerm(lastPtr, poly1->coeff, poly1->pow);
        poly1 = poly1->next;
        while (*lastPtr != nullptr) lastPtr = &((*lastPtr)->next);
    }

    // If poly2 has remaining terms
    while (poly2 != nullptr) {
        insertTerm(lastPtr, poly2->coeff, poly2->pow);
        poly2 = poly2->next;
        while (*lastPtr != nullptr) lastPtr = &((*lastPtr)->next);
    }

    return result;
}

int main() {
    PolyNode* poly1 = nullptr;
    PolyNode* poly2 = nullptr;

    // Example Polynomial 1: 5x^3 + 4x^2 + 2x^1
    insertTerm(&poly1, 5, 3);
    insertTerm(&poly1, 4, 2);
    insertTerm(&poly1, 2, 1);

    // Example Polynomial 2: 3x^3 + 2x^1 + 6x^0
    insertTerm(&poly2, 3, 3);
    insertTerm(&poly2, 2, 1);
    insertTerm(&poly2, 6, 0);

    cout << "Polynomial 1: ";
    display(poly1);

    cout << "Polynomial 2: ";
    display(poly2);

    PolyNode* sum = addPolynomials(poly1, poly2);

    cout << "Resultant Polynomial: ";
    display(sum);

    return 0;
}
