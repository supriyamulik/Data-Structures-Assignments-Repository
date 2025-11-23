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