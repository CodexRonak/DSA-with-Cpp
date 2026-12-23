#include <iostream>
#include <vector>
using namespace std;

template <typename T>
class BinaryTreeNode {
public:
    T data;
    BinaryTreeNode<T>* left;
    BinaryTreeNode<T>* right;

    BinaryTreeNode(T data) : data(data), left(NULL), right(NULL) {}
};

void solve(BinaryTreeNode<int>* root, vector<int>& inorder) {
    if (root == NULL) return;

    solve(root->left, inorder);
    inorder.push_back(root->data);
    solve(root->right, inorder);
}

bool twoSumInBST(BinaryTreeNode<int>* root, int target) {
    vector<int> inorder;
    solve(root, inorder);

    int s = 0;
    int e = (int)inorder.size() - 1;

    while (s < e) {
        int sum = inorder[s] + inorder[e];
        if (sum == target) return true;
        else if (sum > target) e--;
        else s++;
    }
    return false;
}

BinaryTreeNode<int>* insert(BinaryTreeNode<int>* root, int value) {
    if (root == NULL) return new BinaryTreeNode<int>(value);

    if (value < root->data) root->left = insert(root->left, value);
    else root->right = insert(root->right, value);
    return root;
}

void deleteTree(BinaryTreeNode<int>* root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    int n;
    cout << "Number of nodes: ";
    cin >> n;

    BinaryTreeNode<int>* root = NULL;
    cout << "Node values: ";
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;
        root = insert(root, value);
    }

    int target;
    cout << "Target: ";
    cin >> target;

    cout << (twoSumInBST(root, target) ? "true" : "false") << endl;

    deleteTree(root);
    return 0;
}