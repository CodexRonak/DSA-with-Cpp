#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class TreeNode {
public:
    int data;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int data) : data(data), left(NULL), right(NULL) {}
};

TreeNode *solve(vector<int> &preOrder, int mini, int maxi, int &i) {
    if (i >= (int)preOrder.size()) return NULL;
    if (preOrder[i] < mini || preOrder[i] > maxi) return NULL;

    TreeNode *root = new TreeNode(preOrder[i++]);
    root->left = solve(preOrder, mini, root->data, i);
    root->right = solve(preOrder, root->data, maxi, i);

    return root;
}

TreeNode *preOrderTree(vector<int> &preOrder) {
    int i = 0;
    return solve(preOrder, INT_MIN, INT_MAX, i);
}

void printInorder(TreeNode *root) {
    if (root == NULL) return;
    printInorder(root->left);
    cout << root->data << " ";
    printInorder(root->right);
}

void printPreorder(TreeNode *root) {
    if (root == NULL) return;
    cout << root->data << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void deleteTree(TreeNode *root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    int n;
    cout << "Number of nodes: ";
    cin >> n;

    vector<int> preOrder(n);
    cout << "Preorder values: ";
    for (int &value : preOrder) cin >> value;

    TreeNode *root = preOrderTree(preOrder);

    cout << "Inorder: ";
    printInorder(root);
    cout << "\nPreorder: ";
    printPreorder(root);
    cout << endl;

    deleteTree(root);
    return 0;
}