#include <iostream>
#include <utility>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) : data(val), left(NULL), right(NULL) {}
};

pair<int, int> predecessorSuccessor(Node *root, int key)
{
    int pred = -1;
    int succ = -1;

    Node *temp = root;

    while (temp != NULL && temp->data != key) {
        if (temp->data > key) {
            succ = temp->data;
            temp = temp->left;
        } else {
            pred = temp->data;
            temp = temp->right;
        }
    }

    if (temp == NULL) return {pred, succ};  

    Node *leftTree = temp->left;
    while (leftTree != NULL) {
        pred = leftTree->data;
        leftTree = leftTree->right;
    }

    Node *rightTree = temp->right;
    while (rightTree != NULL) {
        succ = rightTree->data;
        rightTree = rightTree->left;
    }

    return {pred, succ};
}

void deleteTree(Node* root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    /*
              10
            /    \
           5      15
          / \    /  \
         3   7  12   20
    */
    Node* root = new Node(10);
    root->left = new Node(5);
    root->right = new Node(15);
    root->left->left = new Node(3);
    root->left->right = new Node(7);
    root->right->left = new Node(12);
    root->right->right = new Node(20);

    int keys[] = {10, 3, 7, 12, 20, 5, 15, 8};
    for (int k : keys) {
        pair<int, int> r = predecessorSuccessor(root, k);
        cout << "key=" << k << " -> pred=" << r.first
             << " succ=" << r.second << endl;
    }

    deleteTree(root);
    return 0;
}