#include <iostream>
#include <string>
using namespace std;

// Node structure for stack
struct Node {
    char data;
    Node* next;
};

// Stack operations using linked list
class Stack {
    Node* top;

public:
    Stack() { top = nullptr; }

    void push(char ch) {
        Node* newNode = new Node;
        newNode->data = ch;
        newNode->next = top;
        top = newNode;
    }

    char pop() {
        if (!top) return '\0';
        char val = top->data;
        Node* temp = top;
        top = top->next;
        delete temp;
        return val;
    }

    char peek() {
        if (!top) return '\0';
        return top->data;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void display() {
        Node* temp = top;
        cout << "Stack (top -> bottom): ";
        if (!temp) {
            cout << "Empty";
        } else {
            while (temp) {
                cout << temp->data << " ";
                temp = temp->next;
            }
        }
        cout << endl;
    }
};

// Function to return precedence of operators
int precedence(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

// Function to check if character is operator
bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

// Function to convert infix to postfix with step-by-step output
string infixToPostfix(string infix) {
    Stack st;
    string postfix = "";
    int step = 1;

    cout << "\nInfix Expression: " << infix << "\n\n";

    for (char ch : infix) {
        cout << "Step " << step++ << ": Reading '" << ch << "'\n";

        if (isalnum(ch)) {
            postfix += ch;
            cout << "  -> Operand: Add '" << ch << "' to postfix\n";
        }
        else if (ch == '(') {
            st.push(ch);
            cout << "  -> Opening parenthesis: Push to stack\n";
        }
        else if (ch == ')') {
            cout << "  -> Closing parenthesis: Pop until '('\n";
            while (!st.isEmpty() && st.peek() != '(') {
                char popped = st.pop();
                postfix += popped;
                cout << "     Pop '" << popped << "' to postfix\n";
            }
            st.pop(); // Remove '('
        }
        else if (isOperator(ch)) {
            cout << "  -> Operator: " << ch << "\n";
            while (!st.isEmpty() && precedence(st.peek()) >= precedence(ch)) {
                char popped = st.pop();
                postfix += popped;
                cout << "     Pop '" << popped << "' (higher/equal precedence) to postfix\n";
            }
            st.push(ch);
            cout << "     Push '" << ch << "' to stack\n";
        }

        cout << "  -> Postfix so far: " << postfix << "\n";
        st.display();
        cout << endl;
    }

    cout << "Step " << step++ << ": End of expression, pop remaining operators\n";
    while (!st.isEmpty()) {
        char popped = st.pop();
        postfix += popped;
        cout << "     Pop '" << popped << "' to postfix\n";
    }

    cout << "\nFinal Postfix Expression: " << postfix << "\n";
    return postfix;
}

int main() {
    string infix;
    cout << "Enter infix expression: ";
    cin >> infix;

    string postfix = infixToPostfix(infix);

    return 0;
}
