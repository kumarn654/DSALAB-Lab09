#include <iostream>
using namespace std;

class Node {
    public:
    int rollNumber;
    Node* left;
    Node* right;

    Node(int rollNumber) {
        this->rollNumber = rollNumber;
        left = NULL;
        right = NULL;
    }
};

Node* insert(Node* root, int val) {
    if (root == NULL) {
        return new Node(val);
    }

    if (val < root->rollNumber) {
        root->left = insert(root->left, val);
    } else if (val > root->rollNumber) {
        root->right = insert(root->right, val);
    }

    return root;
}

void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << root->rollNumber << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;

    int rollNum[7] = {50, 30, 70, 20, 40, 60, 80};
    for (int i =0;i<7; i++) {
        root = insert(root, rollNum[i]);
    }

    int newRoll;
    cout<<"Enter new roll number: ";
    cin>>newRoll;
    cout<<endl;
    root = insert(root, newRoll);

    cout << "Updated Inorder Traversal: ";
    inorder(root);
    cout << endl;

    return 0;
}