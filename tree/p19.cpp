#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    Node(int x) : data(x), left(NULL), right(NULL) {}
};

Node* createParentMapping(Node* root, int target, map<Node*, Node*> &nodeToParent){
    Node* res = NULL;
    nodeToParent[root] = NULL;

    queue<Node*> q;
    q.push(root);

    while(!q.empty()){
        Node* front = q.front();
        q.pop();

        if(front->data == target){
            res = front;
        }

        if(front->left){
            nodeToParent[front->left] = front;
            q.push(front->left);
        }

        if(front->right){
            nodeToParent[front->right] = front;
            q.push(front->right);
        }
    }
    return res;
}

int burnTree(Node* targetNode, map<Node*, Node*> &nodeToParent){
    map<Node*, bool> visited;
    queue<Node*> q;
    int ans = 0;

    q.push(targetNode);
    visited[targetNode] = 1;

    while(!q.empty()){
        bool flag = 0;
        int size = q.size();

        for(int i = 0; i < size; i++){
            Node* front = q.front();
            q.pop();

            if(front->left && !visited[front->left]){
                flag = 1;
                visited[front->left] = 1;
                q.push(front->left);
            }

            if(front->right && !visited[front->right]){
                flag = 1;
                visited[front->right] = 1;
                q.push(front->right);
            }

            if(nodeToParent[front] && !visited[nodeToParent[front]]){
                flag = 1;
                visited[nodeToParent[front]] = 1;
                q.push(nodeToParent[front]);
            }
        }
        if(flag){
            ans++;
        }
    }
    return ans;
}

int minTime(Node* root, int target) {
    map<Node*, Node*> nodeToParent;
    Node* targetNode = createParentMapping(root, target, nodeToParent);
    return burnTree(targetNode, nodeToParent);
}

int main() {
    //          1
    //         / \
    //        2   3
    //       / \   \
    //      4   5   6
    //         /
    //        7
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->right = new Node(6);
    root->left->right->left = new Node(7);

    cout << minTime(root, 2) << endl;   // expected: 3
    return 0;
}