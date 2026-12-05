#include <iostream>
using namespace std;

class Node{
    public:
    int productId;
    Node* left;
    Node* right;

    Node(int val) {
        productId = val;
        left = NULL;
        right = NULL;
    }
};

Node* insert(Node* root, int val) {
    if (root == NULL) {
        return new Node(val);
    }

    if (val < root->productId) {
        root->left = insert(root->left, val);
    } else if (val > root->productId) {
        root->right = insert(root->right, val);
    }

    return root;
}

Node* deleteNode(Node* root, int targetId) {
    if (root == NULL) {
        return NULL;
    }

    if (targetId < root->productId) {
        root->left = deleteNode(root->left, targetId);
    } else if (targetId > root->productId) {
        root->right = deleteNode(root->right, targetId);
    } else {
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }
    }

    return root;
}

void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << root->productId << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;

    int productIds[7] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) {
        root = insert(root, productIds[i]);
    }

    cout << "Before deletion: ";
    inorder(root);
    cout << endl;

    int targetId;
    cout<<"Enter the id to delete: ";
    cin>>targetId;

    root = deleteNode(root, targetId);

    cout<<"After deletion: ";
    inorder(root);
    cout << endl;

    return 0;
}