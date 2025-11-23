#include<iostream>
using namespace std;

struct Node_sdm{
    int data_sdm;
    Node_sdm* left_sdm;
    Node_sdm* right_sdm;
};
Node_sdm* createNode_sdm(int value_sdm)
{
    Node_sdm* newNode_sdm = new Node_sdm();
    newNode_sdm->data_sdm = value_sdm;
    newNode_sdm->left_sdm=newNode_sdm->right_sdm=nullptr;
    return newNode_sdm;
}
Node_sdm* insert_sdm(Node_sdm* root_sdm, int value_sdm)
{
    if(root_sdm==nullptr)
    {
        return createNode_sdm(value_sdm);
    }
    if(value_sdm < root_sdm->data_sdm)
        root_sdm->left_sdm = insert_sdm(root_sdm->left_sdm, value_sdm);
    else if(value_sdm > root_sdm->data_sdm)
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm, value_sdm);

    return root_sdm;
}
Node_sdm* findMin_sdm(Node_sdm* root_sdm)
{
    if(root_sdm == nullptr)
        return nullptr;

    else if(root_sdm->left_sdm == nullptr)
        return root_sdm;

    else
        return findMin_sdm(root_sdm->left_sdm);
}
Node_sdm* findMax_sdm(Node_sdm* root_sdm)
{
    if(root_sdm == nullptr)
        return nullptr;
    else if(root_sdm->right_sdm == nullptr)
        return root_sdm;
    else
        return findMax_sdm(root_sdm->right_sdm);
}
void inorder_sdm(Node_sdm* root_sdm)
{
    if(root_sdm!=nullptr)
    {
        inorder_sdm(root_sdm->left_sdm);
        cout<<root_sdm->data_sdm<<" ";
        inorder_sdm(root_sdm->right_sdm);
    }
}
int main() {
    Node_sdm* root_sdm = nullptr;
    int choice_sdm, value_sdm;

    do {
        cout << "\n--- Binary Search Tree Menu ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Display Inorder Traversal\n";
        cout << "3. Find Minimum Value\n";
        cout << "4. Find Maximum Value\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value_sdm;
                root_sdm = insert_sdm(root_sdm, value_sdm);
                cout << "Node inserted successfully.\n";
                break;

            case 2:
                cout << "Inorder Traversal: ";
                inorder_sdm(root_sdm);
                cout << endl;
                break;

            case 3: {
                Node_sdm* minNode_sdm = findMin_sdm(root_sdm);
                if (minNode_sdm)
                    cout << "Minimum value in BST: " << minNode_sdm->data_sdm << endl;
                else
                    cout << "Tree is empty.\n";
                break;
            }

            case 4: {
                Node_sdm* maxNode_sdm = findMax_sdm(root_sdm);
                if (maxNode_sdm)
                    cout << "Maximum value in BST: " << maxNode_sdm->data_sdm << endl;
                else
                    cout << "Tree is empty.\n";
                break;
            }

            case 5:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice_sdm != 5);

    return 0;
}
