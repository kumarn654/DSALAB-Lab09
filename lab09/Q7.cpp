#include <iostream>
using namespace std;

class Node{
public:
    int emergencyId;
    Node* left;
    Node* right;
    int height;

    Node(int val){
        emergencyId = val;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

class Queue{
public:
    Node* arr[100];
    int front;
    int rear;

    Queue(){
        front = 0;
        rear = 0;
    }

    bool isEmpty(){
        return front == rear;
    }

    void push(Node* n){
        arr[rear++] = n;
    }

    Node* pop(){
        return arr[front++];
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
    return x;
}

Node* leftRotate(Node* x){
    Node* y = x->right;
    Node* t2 = y->left;

    y->left = x;
    x->right = t2;

    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* balanceNode(Node* root, bool& rotated){
    if(root == NULL){
        return NULL;
    }

    updateHeight(root);
    int bf = getBalance(root);

    if(bf > 1 && getBalance(root->left) >= 0){
        rotated = true;
        cout<<"Rotation: LL at "<<root->emergencyId<<endl;
        return rightRotate(root);
    }
    if(bf > 1 && getBalance(root->left) < 0){
        rotated = true;
        cout<<"Rotation: LR at "<<root->emergencyId<<endl;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if(bf < -1 && getBalance(root->right) <= 0){
        rotated = true;
        cout<<"Rotation: RR at "<<root->emergencyId<<endl;
        return leftRotate(root);
    }
    if(bf < -1 && getBalance(root->right) > 0){
        rotated = true;
        cout<<"Rotation: RL at "<<root->emergencyId<<endl;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* insertAVL(Node* root, int val){
    if(root == NULL){
        return new Node(val);
    }

    if(val < root->emergencyId){
        root->left = insertAVL(root->left, val);
    }else if(val > root->emergencyId){
        root->right = insertAVL(root->right, val);
    }else{
        return root;
    }

    bool rotated = false;
    return balanceNode(root, rotated);
}

Node* getMinNode(Node* curr){
    while(curr != NULL && curr->left != NULL){
        curr = curr->left;
    }
    return curr;
}

Node* deleteAVL(Node* root, int val, bool& rotated){
    if(root == NULL){
        return NULL;
    }

    if(val < root->emergencyId){
        root->left = deleteAVL(root->left, val, rotated);
    }else if(val > root->emergencyId){
        root->right = deleteAVL(root->right, val, rotated);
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
            root->emergencyId = succ->emergencyId;
            root->right = deleteAVL(root->right, succ->emergencyId, rotated);
        }
    }

    return balanceNode(root, rotated);
}

void printBF(Node* root){
    if(root == NULL){
        return;
    }
    printBF(root->left);
    cout<<"["<<root->emergencyId<<" BF:"<<getBalance(root)<<"] ";
    printBF(root->right);
}

void inorder(Node* root){
    if(root == NULL){
        return;
    }
    inorder(root->left);
    cout<<root->emergencyId<<" ";
    inorder(root->right);
}

void levelOrder(Node* root){
    if(root == NULL){
        return;
    }

    Queue q;
    q.push(root);

    while(!q.isEmpty()){
        Node* curr = q.pop();
        cout<<curr->emergencyId<<" ";
        if(curr->left != NULL){
            q.push(curr->left);
        }
        if(curr->right != NULL){
            q.push(curr->right);
        }
    }
}

int main(){
    Node* root = NULL;

    int ins[12] = {45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5};
    for(int i=0;i<12;i++){
        cout<<"Insert "<<ins[i]<<": ";
        root = insertAVL(root, ins[i]);
        printBF(root);
        cout<<endl;
    }

    int del[3] = {75, 65, 55};
    for(int i=0;i<3;i++){
        bool rotated = false;
        cout<<"Delete "<<del[i]<<endl;
        root = deleteAVL(root, del[i], rotated);
        if(!rotated){
            cout<<"No rebalancing required"<<endl;
        }
    }

    cout<<"Inorder Traversal: ";
    inorder(root);
    cout<<endl;

    cout<<"Level-Order Traversal: ";
    levelOrder(root);
    cout<<endl;

    return 0;
}