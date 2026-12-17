#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int data;
    Node *left;
    Node *right;

    Node(int d) {
        this->data = d;
        this->left = NULL;
        this->right = NULL;
    }
};

Node* insertIntoBST(Node* root, int data) {
    if (root == NULL) return new Node(data);

    if (data > root->data) root->right = insertIntoBST(root->right, data);
    else root->left = insertIntoBST(root->left, data);

    return root;
}

Node* minVal(Node* root) {
    Node *temp = root;
    while (temp->left != NULL) {      
        temp = temp->left;
    }
    return temp;
}

Node* maxVal(Node* root) {
    Node *temp = root;
    while (temp->right != NULL) {
        temp = temp->right;
    }
    return temp;
}

Node* deleteFromBST(Node* root, int val) {
    if (root == NULL) return NULL;    

    if (root->data == val) {
        // 0 child
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }

        // 1 child (left)
        if (root->left != NULL && root->right == NULL) {
            Node *temp = root->left;
            delete root;
            return temp;
        }

        // 1 child (right)
        if (root->left == NULL && root->right != NULL) {
            Node *temp = root->right;
            delete root;
            return temp;
        }

        // 2 child
        int mini = minVal(root->right)->data;
        root->data = mini;
        root->right = deleteFromBST(root->right, mini);
        return root;
    }
    else if (root->data > val) {
        root->left = deleteFromBST(root->left, val);
        return root;
    }
    else {
        root->right = deleteFromBST(root->right, val);
        return root;
    }
}

void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void deleteTree(Node* root) {
    if (root == NULL) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    Node *root = NULL;

    cout << "Enter data to create a BST (-1 to stop): " << endl;
    int data;
    cin >> data;
    while (data != -1) {
        root = insertIntoBST(root, data);
        cin >> data;
    }

    cout << "Inorder before delete: ";
    inorder(root);
    cout << endl;

    cout << "Enter value to delete (-1 to stop): " << endl;
    cin >> data;
    while (data != -1) {
        root = deleteFromBST(root, data);
        cout << "Inorder after delete:  ";
        inorder(root);
        cout << endl;
        cin >> data;
    }

    deleteTree(root);
    return 0;
}