# **Assignment 24**

## **Title**

You are given a string containing only parentheses characters: '(', ')', '{', '}', '[', and ']'. Your task is to check whether the parentheses are balanced or not.

A string is considered balanced if:
1. Every opening bracket has a corresponding closing bracket of the same type
2. Brackets are closed in the correct order

## **Theory**

The balanced parentheses problem is a classic application of the stack data structure. The key insight is that brackets must be closed in the reverse order of how they were opened, which perfectly matches the Last-In-First-Out (LIFO) behavior of stacks.

**Key Concepts:**

1. **Stack Usage**:
   - Push opening brackets '(', '{', '[' onto the stack
   - When a closing bracket is encountered, check if it matches the top of stack
   - Pop the matching opening bracket from stack
   - If no match found or stack is empty, brackets are unbalanced

2. **Matching Rules**:
   - ')' matches with '('
   - '}' matches with '{'
   - ']' matches with '['

3. **Balance Conditions**:
   - At the end, stack must be empty (all opening brackets matched)
   - Every closing bracket must have a corresponding opening bracket
   - Brackets must be in correct nested order

**Algorithm Steps:**

1. **Initialize** an empty stack
2. **Traverse** the string character by character
3. **For each character**:
   - If it's an opening bracket: Push it onto the stack
   - If it's a closing bracket:
     - Check if stack is empty (no matching opening bracket) → Unbalanced
     - Check if top of stack matches current closing bracket
     - If matches: Pop from stack
     - If doesn't match → Unbalanced
4. **After traversal**: Check if stack is empty
   - Empty stack → Balanced
   - Non-empty stack → Unbalanced (unclosed opening brackets)

**Examples:**

- **Balanced**: "()", "[]", "{}", "([])", "{[()]}", "[({})]"
- **Unbalanced**: "(", ")", ")(", "([)]", "{[}", "(()"
## **Step-by-Step Example: {[()]}**

Let's trace through the string **{[()]}**:

**Initial State:**
- Stack: Empty
- String: {[()]}

**Step 1: Read '{'**
- Opening bracket: Push to stack
- Stack: {
- Status: Continue

**Step 2: Read '['**
- Opening bracket: Push to stack
- Stack: {, [
- Status: Continue

**Step 3: Read '('**
- Opening bracket: Push to stack
- Stack: {, [, (
- Status: Continue

**Step 4: Read ')'**
- Closing bracket: Check stack top
- Stack top: '(' matches with ')'
- Pop from stack
- Stack: {, [
- Status: Continue

**Step 5: Read ']'**
- Closing bracket: Check stack top
- Stack top: '[' matches with ']'
- Pop from stack
- Stack: {
- Status: Continue

**Step 6: Read '}'**
- Closing bracket: Check stack top
- Stack top: '{' matches with '}'
- Pop from stack
- Stack: Empty
- Status: Continue

**End of String:**
- Stack is empty
- Result: **BALANCED ✓**
---
## **Code**

```cpp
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
        cout << "\nResult: BALANCED ✓\n";
        cout << "All brackets are properly matched and closed.\n";
    } else {
        cout << "\nResult: NOT BALANCED ✗\n";
        cout << "Brackets are not properly matched or closed.\n";
    }
    
    return 0;
}
```
## **Output**
![alt text](image.png)
## **Conclusion**

The balanced parentheses checker successfully demonstrates the power and elegance of stack-based solutions for matching problems. This implementation provides an efficient algorithm with linear time complexity O(n) where n is the length of the input string, as each character is processed exactly once with constant-time stack operations. The space complexity is also O(n) in the worst case when all characters are opening brackets that need to be stored in the stack.