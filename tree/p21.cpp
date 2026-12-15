#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) : data(val), left(NULL), right(NULL) {}
};

void flatten(Node* root) {
    Node* curr = root;

    while (curr != NULL) {

        if (curr->left) {
            // left subtree ka sabse right node dhundo
            Node* prev = curr->left;

            while (prev->right) {
                prev = prev->right;
            }

            prev->right = curr->right;   // original right ko jodo
            curr->right = curr->left;    // left ko right bana do
            curr->left = NULL;
        }
        curr = curr->right;
    }
}

// Flatten hone ke baad tree ko print karo
void printList(Node* root) {
    Node* curr = root;
    while (curr != NULL) {
        cout << curr->data;
        if (curr->left != NULL) cout << "(left!=NULL)";
        if (curr->right != NULL) cout << " -> ";
        curr = curr->right;
    }
    cout << endl;
}

// Memory free karne ke liye (flatten ke baad sirf right pointers bachte hain)
void deleteList(Node* root) {
    while (root != NULL) {
        Node* next = root->right;
        delete root;
        root = next;
    }
}

int main() {
    /*
              1
            /   \
           2     5
          / \     \
         3   4     6
    */
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(5);
    root->left->left = new Node(3);
    root->left->right = new Node(4);
    root->right->right = new Node(6);

    flatten(root);

    cout << "Flattened tree: ";
    printList(root);

    deleteList(root);
    return 0;
}