#include <iostream>
using namespace std;

class Node{
    public:
    int employeeId;
    Node* left;
    Node* right;

    Node(int val) {
        employeeId = val;
        left = NULL;
        right = NULL;
    }
};

Node* insert(Node* root, int val) {
    if (root == NULL) {
        return new Node(val);
    }

    if (val < root->employeeId) {
        root->left = insert(root->left, val);
    } else if (val > root->employeeId) {
        root->right = insert(root->right, val);
    }

    return root;
}

Node* getInorderSuccessor(Node* curr) {
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

Node* deleteNode(Node* root, int targetId) {
    if (root == NULL) {
        return NULL;
    }

    if (targetId < root->employeeId) {
        root->left = deleteNode(root->left, targetId);
    } else if (targetId > root->employeeId) {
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
        } else {
            Node* IS = getInorderSuccessor(root->right);
            root->employeeId = IS->employeeId;
            root->right = deleteNode(root->right, IS->employeeId);
        }
    }

    return root;
}

void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << root->employeeId << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;

    int empIds[7] = {50, 30, 70, 20, 40, 60, 80};
    for (int i=0;i<7;i++) {
        root = insert(root, empIds[i]);
    }

    cout<<"Before deletion: ";
    inorder(root);
    cout<<endl;

    int targetId;
    cout<<"Enter employee ID to delete: ";
    cin>>targetId;

    root = deleteNode(root, targetId);

    cout<<"After deletion: ";
    inorder(root);
    cout<<endl;

    return 0;
}