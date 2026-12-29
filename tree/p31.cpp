#include <iostream>
#include <vector>
using namespace std;

class TreeNode {
public:
    int data;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int data) : data(data), left(NULL), right(NULL) {}
};

void inorder(vector<int> &temp, TreeNode *root) {
    if (root == NULL) return;

    inorder(temp, root->left);
    temp.push_back(root->data);
    inorder(temp, root->right);
}

vector<int> mergedArray(const vector<int> &a, const vector<int> &b) {
    size_t i = 0, j = 0;
    vector<int> ans;

    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) ans.push_back(a[i++]);
        else ans.push_back(b[j++]);
    }
    while (i < a.size()) ans.push_back(a[i++]);
    while (j < b.size()) ans.push_back(b[j++]);

    return ans;
}

vector<int> mergeBST(TreeNode *root1, TreeNode *root2) {
    vector<int> a, b;
    inorder(a, root1);
    inorder(b, root2);
    return mergedArray(a, b);
}

TreeNode *insert(TreeNode *root, int value) {
    if (root == NULL) return new TreeNode(value);

    if (value < root->data) root->left = insert(root->left, value);
    else root->right = insert(root->right, value);
    return root;
}

TreeNode *readTree(int number) {
    int n;
    cout << "Tree " << number << " - number of nodes: ";
    cin >> n;

    TreeNode *root = NULL;
    cout << "Tree " << number << " - node values: ";
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;
        root = insert(root, value);
    }
    return root;
}

void deleteTree(TreeNode *root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    TreeNode *root1 = readTree(1);
    TreeNode *root2 = readTree(2);

    cout << "Merged: ";
    for (int value : mergeBST(root1, root2)) cout << value << " ";
    cout << endl;

    deleteTree(root1);
    deleteTree(root2);
    return 0;
}