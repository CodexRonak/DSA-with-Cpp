#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(NULL), right(NULL) {}
};

Node* solve(Node* root, int &k, int target, bool &found) {
    if (root == NULL) return NULL;
    if (root->data == target) return root;

    Node* leftAns  = solve(root->left, k, target, found);
    Node* rightAns = solve(root->right, k, target, found);

    if (leftAns != NULL || rightAns != NULL) {
        if (found) return leftAns ? leftAns : rightAns;
        k--;
        if (k == 0) {
            found = true;
            return root;
        }
        return leftAns ? leftAns : rightAns;
    }
    return NULL;
}

int kthAncestor(Node* root, int k, int node) {
    bool found = false;
    Node* ans = solve(root, k, node, found);
    return found ? ans->data : -1;
}

int main() {
    //        1
    //       / \
    //      2   3
    //     / \
    //    4   5
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);

    cout << kthAncestor(root, 1, 4) << endl; // 2
    cout << kthAncestor(root, 2, 4) << endl; // 1
    cout << kthAncestor(root, 3, 4) << endl; // -1
    return 0;
}