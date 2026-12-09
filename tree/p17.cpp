#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    Node(int x) : data(x), left(NULL), right(NULL) {}
};

Node* solve(vector<int> &postorder, unordered_map<int,int> &mp,
            int &postIdx, int start, int end) {
    if (postIdx < 0 || start > end) return NULL;

    int element = postorder[postIdx--];
    int pos = mp[element];

    Node* root = new Node(element);

    // pehle right, kyunki postorder peeche se padh rahe hain
    root->right = solve(postorder, mp, postIdx, pos + 1, end);
    root->left  = solve(postorder, mp, postIdx, start, pos - 1);
    return root;
}

Node* buildTree(vector<int> &inorder, vector<int> &postorder) {
    int n = inorder.size();
    unordered_map<int,int> mp;
    for (int i = 0; i < n; i++) mp[inorder[i]] = i;

    int postIdx = n - 1;
    return solve(postorder, mp, postIdx, 0, n - 1);
}

void printPreorder(Node* r) {
    if (!r) return;
    cout << r->data << " ";
    printPreorder(r->left);
    printPreorder(r->right);
}

int main() {
    vector<int> inorder   = {4, 8, 2, 5, 1, 6, 3, 7};
    vector<int> postorder = {8, 4, 5, 2, 6, 7, 3, 1};

    Node* root = buildTree(inorder, postorder);
    printPreorder(root);   // expected: 1 2 4 8 5 3 6 7
    cout << endl;
    return 0;
}