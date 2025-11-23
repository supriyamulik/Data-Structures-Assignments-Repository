#include <iostream>
#include <string>
using namespace std;

// ------------------------ Structure Definition ------------------------
typedef struct GNode {
    int flag;          // 0 = atom, 1 = sublist
    string data;       // valid only if flag == 0
    struct GNode* down; // pointer to sublist
    struct GNode* next; // pointer to next element
} *GLL; // typedef for pointer to GNode

// ------------------------ Helper Functions ------------------------

// Create a new node
GLL createNode(int flag, string data = "") {
    GLL temp = new GNode;
    temp->flag = flag;
    temp->data = data;
    temp->down = temp->next = nullptr;
    return temp;
}

// Display the GLL in set notation recursively
void display(GLL head) {
    cout << "{";
    GLL temp = head;
    while (temp) {
        if (temp->flag == 0) {           // Atom
            cout << temp->data;
        } else {                         // Sublist
            display(temp->down);
        }
        if (temp->next) cout << ", ";
        temp = temp->next;
    }
    cout << "}";
}

// Build the given example: 
// S = { p, q, {r, s, t, {}, {u, v}, w, x, {y, z}, a1, b1} }
GLL createExampleSet() {
    // Inner sublists
    GLL uv = createNode(1);
    uv->down = createNode(0, "u");
    uv->down->next = createNode(0, "v");

    GLL yz = createNode(1);
    yz->down = createNode(0, "y");
    yz->down->next = createNode(0, "z");

    GLL emptySet = createNode(1); // {}

    // Inner big set: {r, s, t, {}, {u, v}, w, x, {y, z}, a1, b1}
    GLL inner = createNode(0, "r");
    inner->next = createNode(0, "s");
    inner->next->next = createNode(0, "t");
    inner->next->next->next = emptySet;
    emptySet->next = uv;
    uv->next = createNode(0, "w");
    uv->next->next = createNode(0, "x");
    uv->next->next->next = yz;
    yz->next = createNode(0, "a1");
    yz->next->next = createNode(0, "b1");

    // Wrap inner list as sublist node
    GLL innerList = createNode(1);
    innerList->down = inner;

    // Outer list: {p, q, {...}}
    GLL head = createNode(0, "p");
    head->next = createNode(0, "q");
    head->next->next = innerList;

    return head;
}

// ------------------------ Main Function ------------------------
int main() {
    cout << "Program to represent a Set using Generalized Linked List (GLL)\n";
    GLL S = createExampleSet();

    cout << "\nS = ";
    display(S);
    cout << endl;

    return 0;
}
