#include<iostream>
#include<stack>
#include<queue>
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
Node_sdm* buildTree_sdm()
{
    int data_sdm;
    cout<<"Enter root value: ";
    cin>>data_sdm;

    if(data_sdm==-1)
    {
        return nullptr;
    }
    Node_sdm* root_sdm = createNode_sdm(data_sdm);
    queue<Node_sdm*> q_sdm;
    q_sdm.push(root_sdm);

    while (!q_sdm.empty())
    {
        Node_sdm* current_sdm = q_sdm.front();
        q_sdm.pop();

        cout<<"Enter left child of "<<current_sdm->data_sdm<<"(-1 for no node): ";
        cin>>data_sdm;
        if(data_sdm != -1)
        {
            current_sdm->left_sdm = createNode_sdm(data_sdm);
            q_sdm.push(current_sdm->left_sdm);
        }
        cout<<"Enter right child of "<<current_sdm->data_sdm << ": ";
        cin>>data_sdm;
        if(data_sdm != -1)
        {
            current_sdm->right_sdm = createNode_sdm(data_sdm);
            q_sdm.push(current_sdm->right_sdm);
        }
    }
    return root_sdm;
}

void inorder_sdm(Node_sdm* root_sdm)
{
    if(!root_sdm) return;
    stack<Node_sdm*> st_sdm;
    Node_sdm* current_sdm = root_sdm;

    while (current_sdm != nullptr || !st_sdm.empty())
    {
        while (current_sdm!=nullptr)
        {
            st_sdm.push(current_sdm);
            current_sdm=current_sdm->left_sdm;
        }
        current_sdm=st_sdm.top();
        st_sdm.pop();
        cout<<current_sdm->data_sdm<<" ";
        current_sdm=current_sdm->right_sdm;
    }
}
void preorder_sdm(Node_sdm* root_sdm)
{
    if(!root_sdm) return;
    stack<Node_sdm*> st_sdm;
    st_sdm.push(root_sdm);

    while(!st_sdm.empty())
    {
        Node_sdm* current_sdm = st_sdm.top();
        st_sdm.pop();
        cout<<current_sdm->data_sdm<<" ";

        if(current_sdm->right_sdm)
            st_sdm.push(current_sdm->right_sdm);
        if(current_sdm->left_sdm)
            st_sdm.push(current_sdm->left_sdm);
    }
}
int countLeafNodes_sdm(Node_sdm* root_sdm)
{
    if(!root_sdm) return 0;
    queue<Node_sdm*> q_sdm;
    q_sdm.push(root_sdm);
    int count_sdm = 0;

    while (!q_sdm.empty())
    {
        Node_sdm* current_sdm = q_sdm.front();
        q_sdm.pop();
        if(current_sdm->left_sdm == nullptr && current_sdm->right_sdm == nullptr)
        {
            count_sdm++;
        }
        if(current_sdm->left_sdm)
            q_sdm.push(current_sdm->left_sdm);
        if(current_sdm->right_sdm)
            q_sdm.push(current_sdm->right_sdm);
    }
    return count_sdm;
}
void mirrorTree_sdm(Node_sdm* root_sdm)
{
    if(!root_sdm) return;
    queue<Node_sdm*> q_sdm;
    q_sdm.push(root_sdm);

    while (!q_sdm.empty())
    {
        Node_sdm* current_sdm = q_sdm.front();
        q_sdm.pop();

        Node_sdm* temp_sdm = current_sdm->left_sdm;
        current_sdm->left_sdm = current_sdm->right_sdm;
        current_sdm->right_sdm = temp_sdm;

        if(current_sdm->left_sdm)
            q_sdm.push(current_sdm->left_sdm);
        if(current_sdm->right_sdm)
            q_sdm.push(current_sdm->right_sdm);
        /* code */
    }
    cout<<"Mirror image created successfully.\n";

}
int main() {
    Node_sdm* root_sdm = nullptr;
    int choice_sdm;

    do {
        cout << "\n--- Binary Tree Menu ---\n";
        cout << "1. Create Binary Tree\n";
        cout << "2. Inorder Traversal (Non-Recursive)\n";
        cout << "3. Preorder Traversal (Non-Recursive)\n";
        cout << "4. Count Leaf Nodes\n";
        cout << "5. Mirror Image of Tree\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_sdm;

        switch (choice_sdm) {
            case 1:
                root_sdm = buildTree_sdm();
                break;

            case 2:
                cout << "Inorder Traversal: ";
                inorder_sdm(root_sdm);
                cout << endl;
                break;

            case 3:
                cout << "Preorder Traversal: ";
                preorder_sdm(root_sdm);
                cout << endl;
                break;

            case 4:
                cout << "Number of Leaf Nodes: " << countLeafNodes_sdm(root_sdm) << endl;
                break;

            case 5:
                mirrorTree_sdm(root_sdm);
                break;

            case 6:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice_sdm != 6);

    return 0;
}
