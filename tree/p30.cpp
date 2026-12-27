#include <iostream>
#include <vector>
using namespace std;

template <typename T>
class TreeNode {
public:
    T data;
    TreeNode<T> *left;
    TreeNode<T> *right;

    TreeNode(T data) : data(data), left(NULL), right(NULL) {}
};

void inOrderList(TreeNode<int> *root, vector<int> &inOrder) {
    if (root == NULL) return;

    inOrderList(root->left, inOrder);
    inOrder.push_back(root->data);
    inOrderList(root->right, inOrder);
}

TreeNode<int> *inOrderToBST(vector<int> &inOrder, int s, int e) {
    if (s > e) return NULL;

    int m = (s + e) / 2;

    TreeNode<int> *root = new TreeNode<int>(inOrder[m]);
    root->left = inOrderToBST(inOrder, s, m - 1);
    root->right = inOrderToBST(inOrder, m + 1, e);

    return root;
}

TreeNode<int> *balancedBst(TreeNode<int> *root) {
    vector<int> inOrder;
    inOrderList(root, inOrder);

    int s = 0;
    int e = (int)inOrder.size() - 1;

    return inOrderToBST(inOrder, s, e);
}

TreeNode<int> *insert(TreeNode<int> *root, int value) {
    if (root == NULL) return new TreeNode<int>(value);

    if (value < root->data) root->left = insert(root->left, value);
    else root->right = insert(root->right, value);
    return root;
}

int height(TreeNode<int> *root) {
    if (root == NULL) return 0;
    int l = height(root->left);
    int r = height(root->right);
    return 1 + (l > r ? l : r);
}

void printPreorder(TreeNode<int> *root) {
    if (root == NULL) return;
    cout << root->data << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void deleteTree(TreeNode<int> *root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    int n;
    cout << "Number of nodes: ";
    cin >> n;

    TreeNode<int> *root = NULL;
    cout << "Node values: ";
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;
        root = insert(root, value);
    }

    TreeNode<int> *balanced = balancedBst(root);

    cout << "Height before: " << height(root) << endl;
    cout << "Height after: " << height(balanced) << endl;
    cout << "Preorder of balanced BST: ";
    printPreorder(balanced);
    cout << endl;

    deleteTree(root);
    deleteTree(balanced);
    return 0;
}