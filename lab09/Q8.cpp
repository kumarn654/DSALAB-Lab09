#include <iostream>
using namespace std;

int totalRotations = 0;

class Node{
public:
    int productId;
    Node* left;
    Node* right;
    int height;

    Node(int val){
        productId = val;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

int getHeight(Node* n){
    if(n == NULL){
        return 0;
    }
    return n->height;
}

int maxVal(int a, int b){
    if(a > b){
        return a;
    }
    return b;
}

int updateHeight(Node* root){
    if(root == NULL){
        return 0;
    }
    root->height = 1 + maxVal(getHeight(root->left), getHeight(root->right));
    return root->height;
}

int getBalance(Node* n){
    if(n == NULL){
        return 0;
    }
    return getHeight(n->left) - getHeight(n->right);
}

Node* rightRotate(Node* y){
    Node* x = y->left;
    Node* t2 = x->right;

    x->right = y;
    y->left = t2;

    updateHeight(y);
    updateHeight(x);

    totalRotations++;
    return x;
}

Node* leftRotate(Node* x){
    Node* y = x->right;
    Node* t2 = y->left;

    y->left = x;
    x->right = t2;

    updateHeight(x);
    updateHeight(y);

    totalRotations++;
    return y;
}

Node* balanceNode(Node* root){
    if(root == NULL){
        return NULL;
    }

    updateHeight(root);
    int bf = getBalance(root);

    if(bf > 1 && getBalance(root->left) >= 0){
        return rightRotate(root);
    }
    if(bf > 1 && getBalance(root->left) < 0){
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if(bf < -1 && getBalance(root->right) <= 0){
        return leftRotate(root);
    }
    if(bf < -1 && getBalance(root->right) > 0){
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* insertAVL(Node* root, int val){
    if(root == NULL){
        return new Node(val);
    }

    if(val < root->productId){
        root->left = insertAVL(root->left, val);
    }else if(val > root->productId){
        root->right = insertAVL(root->right, val);
    }else{
        return root;
    }

    return balanceNode(root);
}

Node* getMinNode(Node* curr){
    while(curr != NULL && curr->left != NULL){
        curr = curr->left;
    }
    return curr;
}

Node* deleteAVL(Node* root, int targetId){
    if(root == NULL){
        return NULL;
    }

    if(targetId < root->productId){
        root->left = deleteAVL(root->left, targetId);
    }else if(targetId > root->productId){
        root->right = deleteAVL(root->right, targetId);
    }else{
        if(root->left == NULL){
            Node* temp = root->right;
            delete root;
            return temp;
        }else if(root->right == NULL){
            Node* temp = root->left;
            delete root;
            return temp;
        }else{
            Node* succ = getMinNode(root->right);
            root->productId = succ->productId;
            root->right = deleteAVL(root->right, succ->productId);
        }
    }

    return balanceNode(root);
}

void printAllBalanceFactors(Node* root){
    if(root == NULL){
        return;
    }
    printAllBalanceFactors(root->left);
    cout<<root->productId<<" - "<<getBalance(root)<<" ";
    printAllBalanceFactors(root->right);
}

void displayStatus(Node* root){
    if(root == NULL){
        cout<<"Root: NULL"<<endl;
        cout<<"Height: 0"<<endl;
        cout<<"Rotations: "<<totalRotations<<endl<<endl;
        return;
    }

    cout<<"Root: "<<root->productId<<endl;
    cout<<"Height: "<<getHeight(root)<<endl;
    cout<<"Balance factors: ";
    printAllBalanceFactors(root);
    cout<<endl;
    cout<<"Rotations: "<<totalRotations<<endl<<endl;
}

int main(){
    Node* root = NULL;

    int id[11] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    for(int i=0;i<11;i++){
        root = insertAVL(root, id[i]);
    }
    displayStatus(root);

    int id1[4] = {5, 15, 22, 27};
    for(int i=0;i<4;i++){
        root = insertAVL(root, id1[i]);
        displayStatus(root);
    }

    root = deleteAVL(root, 80);
    displayStatus(root);

    root = insertAVL(root, 90);
    displayStatus(root);
    root = insertAVL(root, 100);
    displayStatus(root);

    root = deleteAVL(root, 70);
    displayStatus(root);
    root = deleteAVL(root, 60);
    displayStatus(root);

    return 0;
}