# Assignment 11

## Title  
### **Implementation of Singly Linked List to Manage ‘Vertex Club’ Membership Records**  

The Department of Computer Engineering has a student club named **‘Vertex Club’** for second, third, and final year students. In this club, the **first member is the President** and the **last member is the Secretary**. The program allows dynamic management of the club membership by enabling the user to **add or delete members**, **count total members**, **display the list of members**, and **concatenate two division lists**. Additional operations include **reversing the list**, **searching for a member by PRN**, and **sorting the list by PRN**, making it a comprehensive tool to manage the club efficiently.

## Theory  

A **Linked List** is a dynamic data structure where elements, called **nodes**, are connected using pointers. Unlike arrays, linked lists do not require contiguous memory, making them suitable for applications where the number of elements may vary over time.

Each node contains two fields:  
1. **Data Field** — stores information; in this program, the **PRN** and **Name** of a club member.  
2. **Pointer Field** — stores the address of the next node in the list.

### Application in Vertex Club
In the context of the **Vertex Club** (a student club in the Computer Engineering department):  
- The **first node** represents the **President**.  
- The **last node** represents the **Secretary**.  
- **Intermediate nodes** represent general **Members**.  

This structure allows dynamic management of membership records, including:  
- **Adding members** at any position (President, Secretary, or in-between).  
- **Deleting members** efficiently without shifting other elements.  
- **Counting members** to track club size dynamically.  
- **Displaying members** in order of joining.  
- **Concatenating lists** for merging members from different divisions.  
- **Reversing the list** to change display order.  
- **Searching by PRN** to find specific members quickly.  
- **Sorting by PRN** for ordered record management.

### Advantages of Using Linked List
- **Dynamic Size:** Memory is allocated as needed; no wastage.  
- **Efficient Insert/Delete:** Adding or removing members does not require shifting elements as in arrays.  
- **Flexibility:** Easy to implement additional operations like reverse, search, and concatenate.  
- **Practical Analogy:** Club membership changes frequently; a linked list reflects real-life addition/removal of members naturally.

This program demonstrates **data structures and algorithms concepts** applied to a real-world scenario, reinforcing understanding of **pointers, dynamic memory allocation, and linked list manipulations** in C++.

## Code
```
#include <iostream>
#include <string>
using namespace std;

// Node structure
struct Node_sdm {
    int PRN_sdm;
    string name_sdm;
    Node_sdm* next_sdm;
};

// Function to allocate memory for new node
Node_sdm* getNode_sdm(int prn_sdm, string nm_sdm) {
    Node_sdm* newNode_sdm = new Node_sdm;
    newNode_sdm->PRN_sdm = prn_sdm;
    newNode_sdm->name_sdm = nm_sdm;
    newNode_sdm->next_sdm = nullptr;
    return newNode_sdm;
}

// Free a node
void freeNode_sdm(Node_sdm* p_sdm) {
    delete p_sdm;
}

// Insert at beginning (President)
void addPresident_sdm(Node_sdm*& head_sdm, int prn_sdm, string nm_sdm) {
    Node_sdm* newNode_sdm = getNode_sdm(prn_sdm, nm_sdm);
    newNode_sdm->next_sdm = head_sdm;
    head_sdm = newNode_sdm;
}

// Insert at end (Secretary)
void addSecretary_sdm(Node_sdm*& head_sdm, int prn_sdm, string nm_sdm) {
    Node_sdm* newNode_sdm = getNode_sdm(prn_sdm, nm_sdm);
    if (head_sdm == nullptr) {
        head_sdm = newNode_sdm;
        return;
    }
    Node_sdm* temp = head_sdm;
    while (temp->next_sdm != nullptr) {
        temp = temp->next_sdm;
    }
    temp->next_sdm = newNode_sdm;
}

// Insert member after President and before Secretary
void addMember_sdm(Node_sdm*& head_sdm, int prn_sdm, string nm_sdm) {
    if (head_sdm == nullptr) {
        cout << "List empty. First add President and Secretary.\n";
        return;
    }
    Node_sdm* temp = head_sdm;
    // stop at second last node (before Secretary)
    while (temp->next_sdm != nullptr && temp->next_sdm->next_sdm != nullptr) {
        temp = temp->next_sdm;
    }
    Node_sdm* newNode_sdm = getNode_sdm(prn_sdm, nm_sdm);
    newNode_sdm->next_sdm = temp->next_sdm;
    temp->next_sdm = newNode_sdm;
}

// Delete member by PRN
void deleteMember_sdm(Node_sdm*& head_sdm, int prn_sdm) {
    if (head_sdm == nullptr) {
        cout << "List empty.\n";
        return;
    }
    if (head_sdm->PRN_sdm == prn_sdm) { // delete President
        Node_sdm* temp = head_sdm;
        head_sdm = head_sdm->next_sdm;
        freeNode_sdm(temp);
        return;
    }
    Node_sdm* curr_sdm = head_sdm, *prev_sdm = nullptr;
    while (curr_sdm != nullptr && curr_sdm->PRN_sdm != prn_sdm) {
        prev_sdm = curr_sdm;
        curr_sdm = curr_sdm->next_sdm;
    }
    if (curr_sdm == nullptr) {
        cout << "Member not found.\n";
        return;
    }
    prev_sdm->next_sdm = curr_sdm->next_sdm;
    freeNode_sdm(curr_sdm);
}

// Count members
int countMembers_sdm(Node_sdm* head_sdm) {
    int cnt_sdm = 0;
    while (head_sdm != nullptr) {
        cnt_sdm++;
        head_sdm = head_sdm->next_sdm;
    }
    return cnt_sdm;
}

// Display list
void display_sdm(Node_sdm* head_sdm) {
    if (head_sdm == nullptr) {
        cout << "No members.\n";
        return;
    }
    cout << "\nClub Members:\n";
    while (head_sdm != nullptr) {
        cout << head_sdm->PRN_sdm << " - " << head_sdm->name_sdm << endl;
        head_sdm = head_sdm->next_sdm;
    }
}

// Concatenate two lists
Node_sdm* concatenate_sdm(Node_sdm* head1_sdm, Node_sdm* head2_sdm) {
    if (head1_sdm == nullptr) return head2_sdm;
    Node_sdm* temp = head1_sdm;
    while (temp->next_sdm != nullptr) temp = temp->next_sdm;
    temp->next_sdm = head2_sdm;
    return head1_sdm;
}

// Reverse linked list
Node_sdm* reverseList_sdm(Node_sdm* head_sdm) {
    Node_sdm* prev_sdm = nullptr, *curr_sdm = head_sdm, *next_sdm = nullptr;
    while (curr_sdm != nullptr) {
        next_sdm = curr_sdm->next_sdm;
        curr_sdm->next_sdm = prev_sdm;
        prev_sdm = curr_sdm;
        curr_sdm = next_sdm;
    }
    return prev_sdm;
}

// Search by PRN
Node_sdm* search_sdm(Node_sdm* head_sdm, int prn_sdm) {
    while (head_sdm != nullptr) {
        if (head_sdm->PRN_sdm == prn_sdm) return head_sdm;
        head_sdm = head_sdm->next_sdm;
    }
    return nullptr;
}

// Sort list by PRN (simple bubble sort)
void sortList_sdm(Node_sdm* head_sdm) {
    if (head_sdm == nullptr) return;
    for (Node_sdm* i = head_sdm; i->next_sdm != nullptr; i = i->next_sdm) {
        for (Node_sdm* j = i->next_sdm; j != nullptr; j = j->next_sdm) {
            if (i->PRN_sdm > j->PRN_sdm) {
                swap(i->PRN_sdm, j->PRN_sdm);
                swap(i->name_sdm, j->name_sdm);
            }
        }
    }
}

int main() {
    Node_sdm* head_sdm = nullptr;
    int choice_sdm, prn_sdm;
    string name_sdm;

    do {
        cout << "\n--- Vertex Club Menu ---\n";
        cout << "1. Add President\n2. Add Secretary\n3. Add Member\n4. Delete Member\n";
        cout << "5. Count Members\n6. Display Members\n7. Concatenate Another List\n";
        cout << "8. Reverse List\n9. Search Member by PRN\n10. Sort by PRN\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                cout << "Enter PRN & Name: ";
                cin >> prn_sdm >> name_sdm;
                addPresident_sdm(head_sdm, prn_sdm, name_sdm);
                break;
            case 2:
                cout << "Enter PRN & Name: ";
                cin >> prn_sdm >> name_sdm;
                addSecretary_sdm(head_sdm, prn_sdm, name_sdm);
                break;
            case 3:
                cout << "Enter PRN & Name: ";
                cin >> prn_sdm >> name_sdm;
                addMember_sdm(head_sdm, prn_sdm, name_sdm);
                break;
            case 4:
                cout << "Enter PRN to delete: ";
                cin >> prn_sdm;
                deleteMember_sdm(head_sdm, prn_sdm);
                break;
            case 5:
                cout << "Total Members: " << countMembers_sdm(head_sdm) << endl;
                break;
            case 6:
                display_sdm(head_sdm);
                break;
            case 7: {
                cout << "Enter members of second division (end with -1):\n";
                Node_sdm* head2_sdm = nullptr;
                while (true) {
                    cout << "PRN (-1 to stop): ";
                    cin >> prn_sdm;
                    if (prn_sdm == -1) break;
                    cout << "Name: ";
                    cin >> name_sdm;
                    addSecretary_sdm(head2_sdm, prn_sdm, name_sdm);
                }
                head_sdm = concatenate_sdm(head_sdm, head2_sdm);
                break;
            }
            case 8:
                head_sdm = reverseList_sdm(head_sdm);
                cout << "List reversed.\n";
                break;
            case 9:
                cout << "Enter PRN to search: ";
                cin >> prn_sdm;
                if (search_sdm(head_sdm, prn_sdm)) cout << "Member Found!\n";
                else cout << "Not Found.\n";
                break;
            case 10:
                sortList_sdm(head_sdm);
                cout << "List sorted by PRN.\n";
                break;
        }
    } while (choice_sdm != 0);

    return 0;
}

```
## Output

![alt text](<Screenshot 2025-10-25 103918.png>)

## Conclusion  

The program successfully implements a **Singly Linked List** to manage *Vertex Club* membership records. It demonstrates dynamic management of student records, allowing addition and deletion of members (including President and Secretary) efficiently. Additional operations like **counting members, displaying the list, concatenation of lists, reversing the list, searching by PRN, and sorting by PRN** provide comprehensive control over membership data.  


