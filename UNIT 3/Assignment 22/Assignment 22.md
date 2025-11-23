# **Assignment 22**

## **Title**

Convert given infix expression Eg. a-b*c-d/e+f into postfix form using stack and show the operations step by step.

## **Theory**

Infix notation is the standard mathematical notation where operators are placed between operands (e.g., A + B). Postfix notation (also known as Reverse Polish Notation) places operators after their operands (e.g., A B +). Converting infix to postfix eliminates the need for parentheses and makes expression evaluation straightforward using a stack.

**Key Concepts:**

1. **Operator Precedence**:
   - Multiplication (*) and Division (/) have higher precedence than Addition (+) and Subtraction (-)
   - Operators with higher precedence are evaluated first
   - Precedence order: `* / > + -`

2. **Operator Associativity**:
   - All arithmetic operators are left-associative
   - When operators have the same precedence, evaluate from left to right

3. **Stack Usage**:
   - Stack stores operators temporarily during conversion
   - Operands are directly added to the output
   - Operators are pushed/popped based on precedence rules

**Algorithm Steps:**

1. **Initialize**: Create an empty stack for operators and an empty string for output
2. **Scan** the infix expression from left to right
3. **For each character**:
   - If it's an **operand** (variable/number): Add it directly to the output
   - If it's an **operator**:
     - Pop operators from stack to output while stack top has greater or equal precedence
     - Push the current operator onto the stack
   - If it's an **opening parenthesis** '(': Push it onto the stack
   - If it's a **closing parenthesis** ')': Pop operators to output until '(' is found
4. **After scanning**: Pop all remaining operators from stack to output
5. **Result**: The output string is the postfix expression

**Precedence Rules:**
- `*` and `/` have precedence value 2
- `+` and `-` have precedence value 1
- When current operator has lower or equal precedence than stack top, pop the stack

## **Step-by-Step Example: a-b*c-d/e+f**

Let's trace through the conversion of the expression **a-b*c-d/e+f**:

**Initial State:**
- Stack: Empty
- Postfix: ""

**Step 1: Read 'a'**
- Operand: Add to postfix
- Stack: Empty
- Postfix: a

**Step 2: Read '-'**
- Operator: Stack empty, push '-'
- Stack: -
- Postfix: a

**Step 3: Read 'b'**
- Operand: Add to postfix
- Stack: -
- Postfix: ab

**Step 4: Read '*'**
- Operator: '*' has higher precedence than '-', push '*'
- Stack: -, *
- Postfix: ab

**Step 5: Read 'c'**
- Operand: Add to postfix
- Stack: -, *
- Postfix: abc

**Step 6: Read '-'**
- Operator: Pop '*' (higher precedence), pop '-' (equal precedence)
- Push current '-'
- Stack: -
- Postfix: abc*-

**Step 7: Read 'd'**
- Operand: Add to postfix
- Stack: -
- Postfix: abc*-d

**Step 8: Read '/'**
- Operator: '/' has higher precedence than '-', push '/'
- Stack: -, /
- Postfix: abc*-d

**Step 9: Read 'e'**
- Operand: Add to postfix
- Stack: -, /
- Postfix: abc*-de

**Step 10: Read '+'**
- Operator: Pop '/' (higher precedence), pop '-' (equal precedence)
- Push current '+'
- Stack: +
- Postfix: abc*-de/-

**Step 11: Read 'f'**
- Operand: Add to postfix
- Stack: +
- Postfix: abc*-de/-f

**Step 12: End of Expression**
- Pop all remaining operators: '+'
- Stack: Empty
- Postfix: abc*-de/-f+

**Final Answer: a-b*c-d/e+f → abc*-de/-f+**

## **Code**

```cpp
#include <iostream>
#include <string>
using namespace std;

// Node structure for stack
struct Node_sdm {
    char data_sdm;
    Node_sdm* next_sdm;
};

// Stack operations using linked list
class Stack_sdm {
    Node_sdm* top_sdm;

public:
    Stack_sdm() { top_sdm = nullptr; }

    void push_sdm(char ch_sdm) {
        Node_sdm* newNode_sdm = new Node_sdm;
        newNode_sdm->data_sdm = ch_sdm;
        newNode_sdm->next_sdm = top_sdm;
        top_sdm = newNode_sdm;
    }

    char pop_sdm() {
        if (!top_sdm) return '\0';
        
        char val_sdm = top_sdm->data_sdm;
        Node_sdm* temp_sdm = top_sdm;
        top_sdm = top_sdm->next_sdm;
        delete temp_sdm;
        return val_sdm;
    }

    char peek_sdm() {
        if (!top_sdm) return '\0';
        return top_sdm->data_sdm;
    }

    bool isEmpty_sdm() {
        return top_sdm == nullptr;
    }

    void display_sdm() {
        Node_sdm* temp_sdm = top_sdm;
        cout << "Stack (top -> bottom): ";
        if (!temp_sdm) {
            cout << "Empty";
        } else {
            while (temp_sdm) {
                cout << temp_sdm->data_sdm << " ";
                temp_sdm = temp_sdm->next_sdm;
            }
        }
        cout << endl;
    }
};

// Function to return precedence of operators
int precedence_sdm(char op_sdm) {
    if (op_sdm == '*' || op_sdm == '/') return 2;
    if (op_sdm == '+' || op_sdm == '-') return 1;
    return 0;
}

// Function to check if character is operator
bool isOperator_sdm(char ch_sdm) {
    return ch_sdm == '+' || ch_sdm == '-' || ch_sdm == '*' || ch_sdm == '/';
}

// Function to convert infix to postfix with step-by-step output
string infixToPostfix_sdm(string infix_sdm) {
    
    Stack_sdm st_sdm;
    string postfix_sdm = "";
    int step_sdm = 1;

    cout << "\nInfix Expression: " << infix_sdm << "\n\n";

    for (char ch_sdm : infix_sdm) //For each character ch_sdm in the string infix_sdm, do something with it.”
    {
        cout << "Step " << step_sdm++ << ": Reading '" << ch_sdm << "'\n";

        if (isalnum(ch_sdm)) {
            postfix_sdm += ch_sdm;
            cout << "  -> Operand: Add '" << ch_sdm << "' to postfix\n";
        }
        else if (ch_sdm == '(') {
            st_sdm.push_sdm(ch_sdm);
            cout << "  -> Opening parenthesis: Push to stack\n";
        }
        else if (ch_sdm == ')') {
            cout << "  -> Closing parenthesis: Pop until '('\n";
            while (!st_sdm.isEmpty_sdm() && st_sdm.peek_sdm() != '(') {
                char popped_sdm = st_sdm.pop_sdm();
                postfix_sdm += popped_sdm;
                cout << "     Pop '" << popped_sdm << "' to postfix\n";
            }
            st_sdm.pop_sdm(); // Remove '('
        }
        else if (isOperator_sdm(ch_sdm)) {
            cout << "  -> Operator: " << ch_sdm << "\n";
            while (!st_sdm.isEmpty_sdm() && precedence_sdm(st_sdm.peek_sdm()) >= precedence_sdm(ch_sdm)) {
                char popped_sdm = st_sdm.pop_sdm();
                postfix_sdm += popped_sdm;
                cout << "     Pop '" << popped_sdm << "' (higher/equal precedence) to postfix\n";
            }
            st_sdm.push_sdm(ch_sdm);
            cout << "     Push '" << ch_sdm << "' to stack\n";
        }

        cout << "  -> Postfix so far: " << postfix_sdm << "\n";
        st_sdm.display_sdm();
        cout << endl;
    }

    cout << "Step " << step_sdm++ << ": End of expression, pop remaining operators\n";
    while (!st_sdm.isEmpty_sdm()) {
        char popped_sdm = st_sdm.pop_sdm();
        postfix_sdm += popped_sdm;
        cout << "     Pop '" << popped_sdm << "' to postfix\n";
    }

    cout << "\nFinal Postfix Expression: " << postfix_sdm << "\n";
    return postfix_sdm;
}

int main() {
    string infix_sdm;
    cout << "Enter infix expression: ";
    cin >> infix_sdm;

    string postfix_sdm = infixToPostfix_sdm(infix_sdm);

    return 0;
}

```
## **Output**
![alt text](image.png)
## **Conclusion**

The infix to postfix conversion algorithm successfully demonstrates the practical application of stack data structure in compiler design and expression evaluation. This implementation provides a systematic approach to eliminate parentheses and operator precedence ambiguity from mathematical expressions, making them easier to evaluate programmatically. 