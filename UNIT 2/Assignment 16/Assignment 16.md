# Assignment 16

## Title  
**Write a C++ program to implement a Set using a Generalized Linked List (GLL).**  
_For example:_  
Let **S = { p, q, {r, s, t, {}, {u, v}, w, x, {y, z}, a1, b1} }_  
Store this structure using a Generalized Linked List and display the elements in correct set notation format._

---

## Theory  

A **Generalized Linked List (GLL)** is a type of linked list where each node can store either:
1. A **data element** (called an atom), or  
2. A **pointer to another list**, forming a hierarchical or nested structure.

This makes GLLs suitable for representing **sets within sets**, **mathematical expressions**, and **hierarchical data**.

---
### Structure of a GLL Node:
Each node in a GLL generally has two fields:
- **flag** → identifies whether the node stores data (`0`) or a sublist (`1`).  
- **ptr** → pointer to the next node in the same list.  
- **down** → pointer to the sublist if the flag is `1`.

---
### Applications:
- Representation of **nested sets** (e.g., `{a, {b, c}, d}`)  
- Representation of **mathematical expressions**  
- Used in **compiler design**, **AI data structures**, and **symbolic computations**

---

## Algorithm  

**Algorithm to Create and Display a Generalized Linked List**

### Step 1: Start  
### Step 2: Create a Node with fields  
   - `flag`, `data`, `down`, and `next`.  
### Step 3: If the input element is an atom, store it in the `data` field and set `flag = 0`.  
### Step 4: If the input element is a sublist, recursively create its list and set `flag = 1`.  
### Step 5: Link the nodes appropriately using `next` pointers.  
### Step 6: For displaying,  
   - Print `{` when entering a sublist.  
   - Print elements recursively separated by commas.  
   - Print `}` when exiting the sublist.  
### Step 7: Stop.
---

## Code 

```
#include <iostream>
#include <string>
using namespace std;

typedef struct GNode_sdm {
    int flag_sdm;
    string data_sdm;
    struct GNode_sdm* down_sdm;
    struct GNode_sdm* next_sdm;
} *GLL_sdm;

GLL_sdm createNode_sdm(int flag_sdm, string data_sdm = "") {
    GLL_sdm temp_sdm = new GNode_sdm;
    temp_sdm->flag_sdm = flag_sdm;
    temp_sdm->data_sdm = data_sdm;
    temp_sdm->down_sdm = temp_sdm->next_sdm = nullptr;
    return temp_sdm;
}

void display_sdm(GLL_sdm head_sdm) {
    cout << "{";
    GLL_sdm temp_sdm = head_sdm;
    while (temp_sdm) {
        if (temp_sdm->flag_sdm == 0) {
            cout << temp_sdm->data_sdm;
        } else {
            display_sdm(temp_sdm->down_sdm);
        }
        if (temp_sdm->next_sdm) cout << ", ";
        temp_sdm = temp_sdm->next_sdm;
    }
    cout << "}";
}

GLL_sdm createExampleSet_sdm() {
    GLL_sdm uv_sdm = createNode_sdm(1);
    uv_sdm->down_sdm = createNode_sdm(0, "u");
    uv_sdm->down_sdm->next_sdm = createNode_sdm(0, "v");

    GLL_sdm yz_sdm = createNode_sdm(1);
    yz_sdm->down_sdm = createNode_sdm(0, "y");
    yz_sdm->down_sdm->next_sdm = createNode_sdm(0, "z");

    GLL_sdm emptySet_sdm = createNode_sdm(1);

    GLL_sdm inner_sdm = createNode_sdm(0, "r");
    inner_sdm->next_sdm = createNode_sdm(0, "s");
    inner_sdm->next_sdm->next_sdm = createNode_sdm(0, "t");
    inner_sdm->next_sdm->next_sdm->next_sdm = emptySet_sdm;
    emptySet_sdm->next_sdm = uv_sdm;
    uv_sdm->next_sdm = createNode_sdm(0, "w");
    uv_sdm->next_sdm->next_sdm = createNode_sdm(0, "x");
    uv_sdm->next_sdm->next_sdm->next_sdm = yz_sdm;
    yz_sdm->next_sdm = createNode_sdm(0, "a1");
    yz_sdm->next_sdm->next_sdm = createNode_sdm(0, "b1");

    GLL_sdm innerList_sdm = createNode_sdm(1);
    innerList_sdm->down_sdm = inner_sdm;

    GLL_sdm head_sdm = createNode_sdm(0, "p");
    head_sdm->next_sdm = createNode_sdm(0, "q");
    head_sdm->next_sdm->next_sdm = innerList_sdm;

    return head_sdm;
}

int main() {
    cout << "Program to represent a Set using Generalized Linked List (GLL)\n";
    GLL_sdm S_sdm = createExampleSet_sdm();

    cout << "\nS = ";
    display_sdm(S_sdm);
    cout << endl;

    return 0;
}

```
## Output
![alt text](image-5.png)

## Conclusion
This program successfully represents a Set using a Generalized Linked List (GLL), allowing the storage and display of nested sets in proper set notation. It demonstrates the recursive structure and flexibility of GLLs for handling hierarchical data efficiently.
