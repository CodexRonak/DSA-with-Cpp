#include <iostream>
#include <climits>
using namespace std;

template <typename T>
class Node {
public:
    T data;
    Node<T>* left;
    Node<T>* right;

    Node(T data) {
        this->data = data;
        left = NULL;
        right = NULL;
    }

    ~Node() {
        delete left;
        delete right;
    }
};

bool solve(Node<int> *root, int min, int max) {
    if (root == NULL) return true;

    if (root->data >= min && root->data <= max) {
        bool left = solve(root->left, min, root->data);
        bool right = solve(root->right, root->data, max);

        return left && right;
    }

    return false;
}

bool validateBST(Node<int> *root) {
    return solve(root, INT_MIN, INT_MAX);
}

int main() {
    /*
        Test 1 (valid BST)
              5
            /   \
           3     8
          / \     \
         2   4     9
    */
    Node<int>* t1 = new Node<int>(5);
    t1->left = new Node<int>(3);
    t1->right = new Node<int>(8);
    t1->left->left = new Node<int>(2);
    t1->left->right = new Node<int>(4);
    t1->right->right = new Node<int>(9);

    cout << "Test 1: " << (validateBST(t1) ? "Valid BST" : "Not a BST") << endl;

    /*
        Test 2 (invalid BST: 4 right subtree mein hai lekin 5 se chhota hai)
              5
            /   \
           3     8
                / \
               4   9
    */
    Node<int>* t2 = new Node<int>(5);
    t2->left = new Node<int>(3);
    t2->right = new Node<int>(8);
    t2->right->left = new Node<int>(4);
    t2->right->right = new Node<int>(9);

    cout << "Test 2: " << (validateBST(t2) ? "Valid BST" : "Not a BST") << endl;

    delete t1;
    delete t2;
    return 0;
}