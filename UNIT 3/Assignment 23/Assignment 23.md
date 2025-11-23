# **Assignment 23**

## **Title**

Write a program to implement multiple stack i.e more than two stack using array and perform following operations on it:
- A. Push
- B. Pop
- C. Stack Overflow
- D. Stack Underflow
- E. Display

## **Theory**

Multiple stacks can be efficiently implemented in a single array by dividing the array into equal segments, where each segment represents one stack. This approach optimizes memory usage compared to creating separate arrays for each stack. The implementation uses linked list approach where each stack maintains its own top pointer and grows independently within its allocated space.

**Key Concepts:**

1. **Array Division Strategy**:
   - Divide array into k equal parts for k stacks
   - Each stack gets size = total_size / number_of_stacks
   - Stack i occupies indices from (i * stack_size) to ((i+1) * stack_size - 1)

2. **Top Pointer Management**:
   - Each stack maintains its own top index
   - Top is initialized to -1 (relative to stack's base) indicating empty stack
   - Top increments on push and decrements on pop

3. **Operations**:
   - **Push**: Add element at top+1 position if space available
   - **Pop**: Remove element from top position if stack not empty
   - **Overflow**: Occurs when top reaches maximum size for that stack
   - **Underflow**: Occurs when attempting to pop from empty stack
   - **Display**: Show all elements in a specific stack

4. **Index Calculation**:
   - Actual array index = (stack_number * stack_size) + relative_top
   - This formula maps logical stack position to physical array location

**Algorithm Steps:**

**Push Operation:**
1. Check if stack top has reached its maximum size
2. If yes, report overflow error
3. If no, increment top and insert element at calculated index
4. Display success message

**Pop Operation:**
1. Check if stack is empty (top == -1)
2. If yes, report underflow error
3. If no, retrieve element at top position
4. Decrement top and return the element

**Display Operation:**
1. Check if stack is empty
2. If yes, display "Stack is empty" message
3. If no, traverse from base to top and print all elements

## **Example Execution**

Let's demonstrate with 3 stacks, each of size 3:

**Initial State:**
- Array size: 9 (3 stacks × 3 size)
- Stack 0: indices 0-2
- Stack 1: indices 3-5
- Stack 2: indices 6-8
- All tops: -1 (empty)

**Operations:**

1. **Push 10 to Stack 0**
   - top[0] becomes 0
   - arr[0] = 10
   - Output: "Pushed 10 to Stack 0"

2. **Push 20 to Stack 0**
   - top[0] becomes 1
   - arr[1] = 20
   - Output: "Pushed 20 to Stack 0"

3. **Push 30 to Stack 1**
   - top[1] becomes 0
   - arr[3] = 30
   - Output: "Pushed 30 to Stack 1"

4. **Push 40 to Stack 0**
   - top[0] becomes 2
   - arr[2] = 40
   - Output: "Pushed 40 to Stack 0"

5. **Push 50 to Stack 0** (Overflow)
   - top[0] is already 2 (max)
   - Output: "Stack Overflow! Stack 0 is full."

6. **Pop from Stack 0**
   - Returns 40
   - top[0] becomes 1
   - Output: "Popped 40 from Stack 0"

7. **Pop from Stack 2** (Underflow)
   - top[2] is -1 (empty)
   - Output: "Stack Underflow! Stack 2 is empty."

8. **Display Stack 0**
   - Output: "Stack 0 elements (bottom to top): 10 20"

**Final Array State:**
- Indices 0-1: 10, 20 (Stack 0)
- Index 3: 30 (Stack 1)
- Other indices: unused
---
## **Code**

```cpp
#include <iostream>
using namespace std;

class MultiStack_sdm {
    int *arr_sdm;
    int *top_sdm;
    int numStacks_sdm;
    int stackSize_sdm;

public:
    MultiStack_sdm(int n_sdm, int size_sdm) {
        numStacks_sdm = n_sdm;
        stackSize_sdm = size_sdm;
        arr_sdm = new int[n_sdm * size_sdm];
        top_sdm = new int[n_sdm];
        for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++)
            top_sdm[i_sdm] = -1;
    }

    ~MultiStack_sdm() {
        delete[] arr_sdm;
        delete[] top_sdm;
    }

    bool isFull_sdm(int stackNum_sdm) {
        return top_sdm[stackNum_sdm] == stackSize_sdm - 1;
    }

    bool isEmpty_sdm(int stackNum_sdm) {
        return top_sdm[stackNum_sdm] == -1;
    }

    void push_sdm(int stackNum_sdm, int value_sdm) {
        if (isFull_sdm(stackNum_sdm)) {
            cout << "Stack Overflow in Stack " << stackNum_sdm + 1 << "!" << endl;
            return;
        }
        top_sdm[stackNum_sdm]++;
        arr_sdm[stackNum_sdm * stackSize_sdm + top_sdm[stackNum_sdm]] = value_sdm;
        cout << "Pushed " << value_sdm << " into Stack " << stackNum_sdm + 1 << endl;
    }

    void pop_sdm(int stackNum_sdm) {
        if (isEmpty_sdm(stackNum_sdm)) {
            cout << "Stack Underflow in Stack " << stackNum_sdm + 1 << "!" << endl;
            return;
        }
        int popped_sdm = arr_sdm[stackNum_sdm * stackSize_sdm + top_sdm[stackNum_sdm]];
        top_sdm[stackNum_sdm]--;
        cout << "Popped " << popped_sdm << " from Stack " << stackNum_sdm + 1 << endl;
    }

    void display_sdm(int stackNum_sdm) {
        if (isEmpty_sdm(stackNum_sdm)) {
            cout << "Stack " << stackNum_sdm + 1 << " is Empty!" << endl;
            return;
        }
        cout << "Stack " << stackNum_sdm + 1 << " (Top -> Bottom): ";
        for (int i_sdm = top_sdm[stackNum_sdm]; i_sdm >= 0; i_sdm--) {
            cout << arr_sdm[stackNum_sdm * stackSize_sdm + i_sdm] << " ";
        }
        cout << endl;
    }
};

int main() {
    int n_sdm, size_sdm, choice_sdm, stackNum_sdm, value_sdm;

    cout << "Enter number of stacks: ";
    cin >> n_sdm;
    cout << "Enter size for each stack: ";
    cin >> size_sdm;

    MultiStack_sdm ms_sdm(n_sdm, size_sdm);

    while (true) {
        cout << "\n===== Multiple Stack Operations =====\n";
        cout << "1. Push\n";
        cout << "2. Pop\n";
        cout << "3. Check if Stack is Empty\n";
        cout << "4. Check if Stack is Full\n";
        cout << "5. Display\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        if (choice_sdm == 6) break;

        cout << "Enter stack number (1 - " << n_sdm << "): ";
        cin >> stackNum_sdm;
        stackNum_sdm--;

        switch (choice_sdm) {
            case 1:
                cout << "Enter value to push: ";
                cin >> value_sdm;
                ms_sdm.push_sdm(stackNum_sdm, value_sdm);
                break;

            case 2:
                ms_sdm.pop_sdm(stackNum_sdm);
                break;

            case 3:
                if (ms_sdm.isEmpty_sdm(stackNum_sdm))
                    cout << "Stack " << stackNum_sdm + 1 << " is Empty (Underflow condition)!" << endl;
                else
                    cout << "Stack " << stackNum_sdm + 1 << " is NOT Empty." << endl;
                break;

            case 4:
                if (ms_sdm.isFull_sdm(stackNum_sdm))
                    cout << "Stack " << stackNum_sdm + 1 << " is Full (Overflow condition)!" << endl;
                else
                    cout << "Stack " << stackNum_sdm + 1 << " is NOT Full." << endl;
                break;

            case 5:
                ms_sdm.display_sdm(stackNum_sdm);
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }
    }

    return 0;
}
```
## **Output**
![alt text](image-2.png)
## **Conclusion**

The multiple stack implementation using a single array demonstrates an efficient memory management technique that is particularly useful in scenarios where multiple stacks are needed but their individual sizes are predictable and fixed. This approach achieves optimal space utilization by dividing a contiguous memory block into equal segments, ensuring that each stack operates independently without interfering with others while sharing the same underlying storage structure. 