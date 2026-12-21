#include <iostream>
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

int solve(Node<int>* root, int k, int &i){
    if(root == NULL){
        return -1;
    }

    int left = solve(root->left, k, i);
    if(left != -1) return left;

    i++;
    if(i == k) return root->data;

    return solve(root->right, k , i);
}

int kthSmallest(Node<int>* root, int k) {
    int i = 0;
    int ans = solve(root, k, i);
    return ans;
}

int main() {
    /*
              10
            /    \
           5      15
          / \    /  \
         3   7  12   20

        Inorder: 3 5 7 10 12 15 20
    */
    Node<int>* root = new Node<int>(10);
    root->left = new Node<int>(5);
    root->right = new Node<int>(15);
    root->left->left = new Node<int>(3);
    root->left->right = new Node<int>(7);
    root->right->left = new Node<int>(12);
    root->right->right = new Node<int>(20);

    int ks[] = {1, 3, 4, 7, 8};
    for (int k : ks) {
        cout << "k=" << k << " -> " << kthSmallest(root, k) << endl;
    }

    delete root;
    return 0;
}