#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) : data(val), left(NULL), right(NULL) {}
};

Node *LCAinaBST(Node *root, Node *P, Node *Q)
{
    while(root != NULL){
        if(root->data > P->data && root->data > Q->data){
            root = root->left;
        }
        else if(root->data < P->data && root->data < Q->data){
            root = root->right;
        }
        else return root;
    }
    return NULL;
}

void deleteTree(Node* root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    /*
                20
              /    \
            10      30
           /  \    /  \
          5   15  25   35
              / \
             12  17
    */
    Node* root = new Node(20);
    root->left = new Node(10);
    root->right = new Node(30);
    root->left->left = new Node(5);
    root->left->right = new Node(15);
    root->right->left = new Node(25);
    root->right->right = new Node(35);
    root->left->right->left = new Node(12);
    root->left->right->right = new Node(17);

    // Test cases: {P, Q}
    int tests[][2] = {{5, 15}, {12, 17}, {5, 35}, {25, 35}, {10, 12}};

    for (auto &t : tests) {
        // P aur Q ke liye tree se nodes dhundo
        Node* P = root;
        while (P && P->data != t[0]) P = (t[0] < P->data) ? P->left : P->right;

        Node* Q = root;
        while (Q && Q->data != t[1]) Q = (t[1] < Q->data) ? Q->left : Q->right;

        Node* lca = LCAinaBST(root, P, Q);
        cout << "LCA(" << t[0] << ", " << t[1] << ") = " << lca->data << endl;
    }

    deleteTree(root);
    return 0;
}