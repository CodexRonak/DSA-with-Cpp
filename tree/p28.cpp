#include <iostream>
#include <vector>
using namespace std;

template <typename T>
class TreeNode {
public:
    T data;
    TreeNode<T>* left;
    TreeNode<T>* right;

    TreeNode(T data) : data(data), left(NULL), right(NULL) {}
};

void solve(TreeNode<int>* root, vector<TreeNode<int>*>& inorder) {
    if (root == NULL) return;

    solve(root->left, inorder);
    inorder.push_back(root);
    solve(root->right, inorder);
}

TreeNode<int>* flatten(TreeNode<int>* root) {
    if (root == NULL) return NULL;
    vector<TreeNode<int>*> inorder;
    solve(root, inorder);

    TreeNode<int>* newRoot = new TreeNode<int>(inorder[0]->data);
    TreeNode<int>* curr = newRoot;

    for (size_t i = 1; i < inorder.size(); i++) {
        TreeNode<int>* temp = new TreeNode<int>(inorder[i]->data);
        curr->left = NULL;
        curr->right = temp;
        curr = temp;
    }
    curr->left = NULL;
    curr->right = NULL;
    return newRoot;
}

TreeNode<int>* insert(TreeNode<int>* root, int value) {
    if (root == NULL) return new TreeNode<int>(value);

    if (value < root->data) root->left = insert(root->left, value);
    else root->right = insert(root->right, value);
    return root;
}

void deleteTree(TreeNode<int>* root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    int n;
    cout << "Number of nodes: ";
    cin >> n;

    TreeNode<int>* root = NULL;
    cout << "Node values: ";
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;
        root = insert(root, value);
    }

    TreeNode<int>* flat = flatten(root);

    cout << "Flattened: ";
    for (TreeNode<int>* curr = flat; curr != NULL; curr = curr->right) {
        cout << curr->data << " ";
    }
    cout << endl;

    deleteTree(root);
    deleteTree(flat);
    return 0;
}