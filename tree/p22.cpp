#include<bits/stdc++.h>
using namespace std;

class Node{
    public:
        int data;
        Node *left;
        Node *right;

        Node(int d){
            this->data = d;
            this->left = NULL;
            this->right = NULL;
        }
};

void insertIntoBST(Node* &root, int data){
    if(root==NULL){
        root = new Node(data);
        return;
    }

    if(data > root->data){
        insertIntoBST(root->right, data);
    }
    else{
        insertIntoBST(root->left, data);
    }
}

void takeInput(Node* &root){
    int data;
    cin >> data;

    while(data != -1){
        insertIntoBST(root, data);
        cin >> data;
    }
}

int main(){
    Node *root = NULL;
    cout << "Enter the to create a BST: " << endl;
    takeInput(root);
}