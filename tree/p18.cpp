#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    Node(int x) : data(x), left(NULL), right(NULL) {}
};

int findPos(vector<int> &inorder, int n, int ele){
    for(int i = 0; i < n; i++){
        if(ele == inorder[i]){
            return i;
        }
    }
    return -1;
}

Node* solve(vector<int> &inorder, vector<int> &postorder, int n, int &postOrderIndex, int startIndex, int endIndex){
    if(postOrderIndex < 0 || startIndex > endIndex) return NULL;

    int element = postorder[postOrderIndex--];
    int pos = findPos(inorder, n, element);

    Node* root = new Node(element);

    root->right = solve(inorder, postorder, n, postOrderIndex, pos + 1, endIndex);
    root->left = solve(inorder, postorder, n, postOrderIndex, startIndex, pos - 1);
    return root;
}

Node *buildTree(vector<int> &inorder, vector<int> &postorder) {
    int n = inorder.size();
    int postOrderIndex = n - 1;

    Node* ans = solve(inorder, postorder, n, postOrderIndex, 0, n - 1);
    return ans;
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