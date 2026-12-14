#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) : data(val), left(NULL), right(NULL) {}
};

vector<int> morrisTraversalInorder(Node* root) {
    vector<int> ans;
    Node* curr = root;

    while (curr != NULL) {
        if (curr->left == NULL) {
            ans.push_back(curr->data);
            curr = curr->right;
        }
        else {
            // inorder predecessor dhundo
            Node* prev = curr->left;
            while (prev->right && prev->right != curr) {
                prev = prev->right;
            }

            if (prev->right == NULL) {
                prev->right = curr;      // temporary thread banao
                curr = curr->left;
            }
            else {
                prev->right = NULL;      // thread hatao
                ans.push_back(curr->data);
                curr = curr->right;
            }
        }
    }
    return ans;
}

// Tree ki memory free karne ke liye
void deleteTree(Node* root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    /*
              1
            /   \
           2     3
          / \
         4   5
    */
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);

    vector<int> result = morrisTraversalInorder(root);

    cout << "Inorder Traversal: ";
    for (int x : result) {
        cout << x << " ";
    }
    cout << endl;

    deleteTree(root);
    return 0;
}