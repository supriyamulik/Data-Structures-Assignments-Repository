#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool isOpening(char ch) {
    return (ch == '(' || ch == '{' || ch == '[');
}

bool isClosing(char ch) {
    return (ch == ')' || ch == '}' || ch == ']');
}

bool isMatching(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

bool isBalanced(const string &str) {
    stack<char> st;
    for (char ch : str) {
        if (isOpening(ch)) {
            st.push(ch);
        } else if (isClosing(ch)) {
            if (st.empty()) return false;      // closing with no opening
            if (!isMatching(st.top(), ch)) return false; // mismatch
            st.pop();
        }
        // ignore other characters (operands, operators, whitespace)
    }
    return st.empty();
}

int main() {
    string input;
    cout << "Enter a string with brackets: ";
    getline(cin, input); // reads whole line (including spaces)

    if (isBalanced(input)) {
        cout << "\nResult: BALANCED\n";
        cout << "All brackets are properly matched and closed.\n";
    } else {
        cout << "\nResult: NOT BALANCED ✗\n";
        cout << "Brackets are not properly matched or closed.\n";
    }
    return 0;
}
