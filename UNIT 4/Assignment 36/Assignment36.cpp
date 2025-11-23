/*
Write a program, using trees, to assign the roll nos. to the students of your
lass as per their previous years result. i.e topper will be roll no. 1
*/
#include<iostream>
using namespace std;
struct Node_sdm{
    string name_sdm;
    int marks_sdm;
    Node_sdm* left_sdm;
    Node_sdm* right_sdm;
};

Node_sdm* createNode_sdm(string name_sdm, int marks_sdm)
{
    Node_sdm* newNode_sdm = new Node_sdm();
    newNode_sdm->name_sdm = name_sdm;
    newNode_sdm->marks_sdm = marks_sdm;
    newNode_sdm->left_sdm=newNode_sdm->right_sdm=nullptr;

    return newNode_sdm;
}
Node_sdm* insert_sdm(Node_sdm* root_sdm, string name_sdm, int marks_sdm)
{
    if(root_sdm == nullptr)
        return createNode_sdm(name_sdm,marks_sdm);

    if(marks_sdm < root_sdm->marks_sdm)
        root_sdm->left_sdm=insert_sdm(root_sdm->left_sdm, name_sdm, marks_sdm);

    else
        root_sdm->right_sdm = insert_sdm(root_sdm->right_sdm,name_sdm,marks_sdm);

    return root_sdm;
}

void assignRoll_sdm(Node_sdm* root_sdm, int &roll_sdm)
{
    if(root_sdm==nullptr)
        return;
    assignRoll_sdm(root_sdm->right_sdm, roll_sdm);

    cout << "Roll No. " << roll_sdm++ << " -> " << root_sdm->name_sdm << " (Marks: " << root_sdm->marks_sdm << ")\n";
    assignRoll_sdm(root_sdm->left_sdm, roll_sdm);
}
int main() {
    Node_sdm* root_sdm = nullptr;
    int n_sdm;
    cout << "Enter number of students: ";
    cin >> n_sdm;

    for (int i_sdm = 0; i_sdm < n_sdm; i_sdm++) {
        string name_sdm;
        int marks_sdm;
        cout << "\nEnter name of student " << i_sdm + 1 << ": ";
        cin >> name_sdm;
        cout << "Enter marks of " << name_sdm << ": ";
        cin >> marks_sdm;
        root_sdm = insert_sdm(root_sdm, name_sdm, marks_sdm);
    }

    cout << "\n--- Roll Numbers Based on Marks ---\n";
    int roll_sdm = 1;
    assignRoll_sdm(root_sdm, roll_sdm);

    return 0;
}
