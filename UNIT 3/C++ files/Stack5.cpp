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