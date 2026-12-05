#include <iostream>
using namespace std;

class Node {
    public:
    int bookId;
    Node* left;
    Node* right;

    Node(int bookId) {
        this->bookId = bookId;
        left = NULL;
        right = NULL;
    }
};

Node* insert(Node* root, int val) {
    if (root == NULL) {
        return new Node(val);
    }

    if (val < root->bookId) {
        root->left = insert(root->left, val);
    } else if (val > root->bookId) {
        root->right = insert(root->right, val);
    }

    return root;
}

bool search(Node* root, int targetId) {
    if (root == NULL) {
        return false;
    }

    if (targetId == root->bookId) {
        return true;
    } else if (targetId < root->bookId) {
        return search(root->left, targetId);
    } else {
        return search(root->right, targetId);
    }
    
}

int main() {
    Node* root = NULL;

    int bookIds[7] = {45, 25, 65, 15, 35, 55, 75};
    for (int i =0;i<7;i++) {
        root = insert(root, bookIds[i]);
    }

    int id1; 
    int id2;
    cout << "Enter the book id : ";
    cin >> id1;
    if (search(root, id1)) {
        cout<<"Book ID:"<<id1<<" - exists in the library." << endl;
    } else {
        cout<<"Book ID:"<< id1 <<"-  does not exist in the library." << endl;
    }

    cout << "Enter the non exist book id to search: ";
    cin >> id2;
    if (search(root, id2)) {
        cout <<"Book ID: "<<id2<<" exists in the library." << endl;
    } else {
        cout <<"Book ID: "<<id2<<" does not exist in the library." << endl;
    }

    return 0;
}