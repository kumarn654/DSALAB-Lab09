#include <iostream>
using namespace std;

class Node{
    public:
    int patientId;
    Node* left;
    Node* right;

    Node(int val) {
        patientId = val;
        left = NULL;
        right = NULL;
    }
};

Node* insert(Node* root, int val) {
    if (root == NULL) {
        return new Node(val);
    }

    if (val < root->patientId) {
        root->left = insert(root->left, val);
    } else if (val > root->patientId) {
        root->right = insert(root->right, val);
    }

    return root;
}

Node* deleteNode(Node* root, int targetId) {
    if (root == NULL) {
        return NULL;
    }

    if (targetId < root->patientId) {
        root->left = deleteNode(root->left, targetId);
    } else if (targetId > root->patientId) {
        root->right = deleteNode(root->right, targetId);
    } else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
    }

    return root;
}

void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << root->patientId << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;

    int patientIds[6] = {50, 30, 70, 20, 40, 60};
    for (int i=0;i<6;i++) {
        root = insert(root, patientIds[i]);
    }

    cout <<"Before deletion: ";
    inorder(root);
    cout<<endl;

    int targetId;
    cout<<"Enter the patient id to delete: ";
    cin>>targetId;

    root = deleteNode(root, targetId);

    cout<<"After deletion: ";
    inorder(root);
    cout<<endl;

    return 0;
}