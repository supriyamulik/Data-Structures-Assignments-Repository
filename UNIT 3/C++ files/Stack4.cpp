#include <iostream>
#include <stack>
#include <string>
using namespace std;

// Function to check if character is opening bracket
bool isOpening_sdm(char ch_sdm) {
    return (ch_sdm == '(' || ch_sdm == '{' || ch_sdm == '[');
}

// Function to check if brackets match
bool isMatching_sdm(char open_sdm, char close_sdm) {
    return (open_sdm == '(' && close_sdm == ')') ||
           (open_sdm == '{' && close_sdm == '}') ||
           (open_sdm == '[' && close_sdm == ']');
}

// Function to check if parentheses are balanced
bool isBalanced_sdm(string str_sdm) {
    stack<char> stack_sdm;
    
    for (int i_sdm = 0; i_sdm < str_sdm.length(); i_sdm++) {
        char ch_sdm = str_sdm[i_sdm];
        
        // If opening bracket, push to stack
        if (isOpening_sdm(ch_sdm)) {
            stack_sdm.push(ch_sdm);
        }
        // If closing bracket
        else {
            // Check if stack is empty (no matching opening bracket)
            if (stack_sdm.empty()) {
                return false;
            }
            
            // Check if top of stack matches current closing bracket
            if (isMatching_sdm(stack_sdm.top(), ch_sdm)) {
                stack_sdm.pop();
            } else {
                return false;
            }
        }
    }
    
    // If stack is empty, all brackets are balanced
    return stack_sdm.empty();
}

int main() {
    string input_sdm;
    
    
    cout << "Enter a string with brackets: ";
    cin >> input_sdm;
    
    if (isBalanced_sdm(input_sdm)) {
        cout << "\nResult: BALANCED \n";
        cout << "All brackets are properly matched and closed.\n";
    } else {
        cout << "\nResult: NOT BALANCED ✗\n";
        cout << "Brackets are not properly matched or closed.\n";
    }
    
    return 0;
}