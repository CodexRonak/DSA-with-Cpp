#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    Node(int x) : data(x), left(NULL), right(NULL) {}
};

class Solution {
public:
    // first  = max sum if root IS included
    // second = max sum if root is NOT included
    pair<int, int> solve(Node *root) {
        if (root == NULL) return {0, 0};

        pair<int, int> left = solve(root->left);
        pair<int, int> right = solve(root->right);

        pair<int, int> res;
        res.first = root->data + left.second + right.second;
        res.second = max(left.first, left.second) + max(right.first, right.second);
        return res;
    }

    int getMaxSum(Node *root) {
        pair<int, int> ans = solve(root);
        return max(ans.first, ans.second);
    }
};

int main() {
    //        1
    //       / \
    //      2   3
    //     /   / \
    //    4   5   6
    Node *root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->right->left = new Node(5);
    root->right->right = new Node(6);

    Solution s;
    cout << s.getMaxSum(root) << endl;  // expected: 15 (4 + 5 + 6)
    return 0;
}