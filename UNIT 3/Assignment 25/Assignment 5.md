# **Postfix Expression Evaluation**

## **Title**

You are given a postfix expression (also known as Reverse Polish Notation) consisting of single-digit operands and binary operators (+, -, *, /). Your task is to evaluate the expression using stack and return its result.

## **Theory**

Postfix notation (Reverse Polish Notation) is a mathematical notation where operators follow their operands, eliminating the need for parentheses and making expression evaluation straightforward using a stack. Unlike infix notation which requires precedence rules and parentheses, postfix expressions can be evaluated in a single left-to-right scan.

**Key Concepts:**

1. **Postfix Notation**:
   - Operators appear after their operands
   - Example: Infix "3 + 4" becomes Postfix "3 4 +"
   - Example: Infix "(5 + 3) * 2" becomes Postfix "5 3 + 2 *"

2. **Stack Usage**:
   - Stack stores operands temporarily
   - When an operand is encountered, push it onto the stack
   - When an operator is encountered, pop two operands, perform operation, push result back

3. **Evaluation Order**:
   - First popped operand is the second operand (right operand)
   - Second popped operand is the first operand (left operand)
   - This order is crucial for non-commutative operations (-, /)

**Algorithm Steps:**

1. **Initialize** an empty stack
2. **Scan** the postfix expression from left to right
3. **For each character**:
   - If it's an **operand** (digit): Push it onto the stack
   - If it's an **operator** (+, -, *, /):
     - Pop the top element (second operand)
     - Pop the next element (first operand)
     - Perform the operation: first operand [operator] second operand
     - Push the result back onto the stack
4. **After scanning**: The stack contains exactly one element (the final result)
5. **Return** the top element of the stack

**Example:**

Postfix: "5 3 + 2 *"
- Push 5: Stack = [5]
- Push 3: Stack = [5, 3]
- Operator '+': Pop 3, Pop 5, Compute 5+3=8, Push 8: Stack = [8]
- Push 2: Stack = [8, 2]
- Operator '*': Pop 2, Pop 8, Compute 8*2=16, Push 16: Stack = [16]
- Result: 16

## **Code**

```cpp
#include <iostream>
#include <stack>
#include <string>
using namespace std;

// Function to check if character is an operator
bool isOperator_sdm(char ch_sdm) {
    return (ch_sdm == '+' || ch_sdm == '-' || ch_sdm == '*' || ch_sdm == '/');
}

// Function to perform arithmetic operation
int performOperation_sdm(int operand1_sdm, int operand2_sdm, char op_sdm) {
    switch (op_sdm) {
        case '+':
            return operand1_sdm + operand2_sdm;
        case '-':
            return operand1_sdm - operand2_sdm;
        case '*':
            return operand1_sdm * operand2_sdm;
        case '/':
            if (operand2_sdm == 0) {
                cout << "Error: Division by zero!" << endl;
                return 0;
            }
            return operand1_sdm / operand2_sdm;
        default:
            return 0;
    }
}

// Function to evaluate postfix expression
int evaluatePostfix_sdm(string postfix_sdm) {
    stack<int> stack_sdm;
    
    cout << "\n--- Step by Step Evaluation ---\n\n";
    
    int step_sdm = 1;
    
    for (int i_sdm = 0; i_sdm < postfix_sdm.length(); i_sdm++) {
        char ch_sdm = postfix_sdm[i_sdm];
        
        // Skip spaces
        if (ch_sdm == ' ') {
            continue;
        }
        
        cout << "Step " << step_sdm++ << ": Reading '" << ch_sdm << "'\n";
        
        // If character is a digit (operand)
        if (isdigit(ch_sdm)) {
            int value_sdm = ch_sdm - '0';  // Convert char to int
            stack_sdm.push(value_sdm);
            cout << "  -> Operand: Push " << value_sdm << " to stack\n";
        }
        // If character is an operator
        else if (isOperator_sdm(ch_sdm)) {
            // Pop two operands
            int operand2_sdm = stack_sdm.top();
            stack_sdm.pop();
            int operand1_sdm = stack_sdm.top();
            stack_sdm.pop();
            
            cout << "  -> Operator: Pop " << operand2_sdm << " and " << operand1_sdm << "\n";
            
            // Perform operation
            int result_sdm = performOperation_sdm(operand1_sdm, operand2_sdm, ch_sdm);
            
            cout << "  -> Compute: " << operand1_sdm << " " << ch_sdm << " " 
                 << operand2_sdm << " = " << result_sdm << "\n";
            
            // Push result back to stack
            stack_sdm.push(result_sdm);
            cout << "  -> Push result " << result_sdm << " to stack\n";
        }
        
        // Display current stack
        if (!stack_sdm.empty()) {
            cout << "  -> Stack (bottom to top): ";
            stack<int> temp_sdm = stack_sdm;
            int arr_sdm[100];
            int size_sdm = 0;
            
            while (!temp_sdm.empty()) {
                arr_sdm[size_sdm++] = temp_sdm.top();
                temp_sdm.pop();
            }
            
            for (int j_sdm = size_sdm - 1; j_sdm >= 0; j_sdm--) {
                cout << arr_sdm[j_sdm];
                if (j_sdm > 0) cout << ", ";
            }
            cout << "\n";
        }
        cout << "\n";
    }
    
    // Final result is at top of stack
    return stack_sdm.top();
}

int main() {
    string postfix_sdm;
    
    
    cout << "Enter postfix expression (use spaces between tokens): ";
    getline(cin, postfix_sdm);
    
    int result_sdm = evaluatePostfix_sdm(postfix_sdm);
    
    cout << "--- Final Result ---\n";
    cout << "Postfix Expression: " << postfix_sdm << "\n";
    cout << "Evaluated Result: " << result_sdm << "\n\n";
    
    return 0;
}
```

## **Output**
![alt text](image.png)
## **Conclusion**

The postfix expression evaluation algorithm elegantly demonstrates how stack data structures simplify complex computational problems by providing a natural mechanism for handling operands and operators in the correct order. This implementation achieves optimal linear time complexity O(n) where n is the length of the postfix expression, as each character is processed exactly once with constant-time stack operations for push and pop. The space complexity is O(n) in the worst case when all operands are pushed before any operator is encountered, though typical expressions use significantly less space.