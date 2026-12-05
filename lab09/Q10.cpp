#include <iostream>
using namespace std;

class Node{
public:
    int moduleId;
    Node* left;
    Node* right;
    int height;

    Node(int val){
        moduleId = val;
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
        return front==rear;
    }

    void push(Node* n){
        arr[rear++] = n;
    }

    Node* pop(){
        return arr[front++];
    }
};

int getHeight(Node* n){
    if(n==NULL){
        return 0;
    }
    return n->height;
}

int maxVal(int a, int b){
    if(a>b){
        return a;
    }
    return b;
}

int updateHeight(Node* root){
    if(root==NULL){
        return 0;
    }
    root->height = 1+maxVal(getHeight(root->left), getHeight(root->right));
    return root->height;
}

int getBalance(Node* n){
    if(n==NULL){
        return 0;
    }
    return getHeight(n->left)-getHeight(n->right);
}

Node* insertBST(Node* root, int val){
    if(root==NULL){
        return new Node(val);
    }

    if(val<root->moduleId){
        root->left = insertBST(root->left, val);
    }else if(val>root->moduleId){
        root->right = insertBST(root->right, val);
    }

    updateHeight(root);
    return root;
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

Node* convertBSTtoAVL(Node* root){
    if(root==NULL){
        return NULL;
    }

    root->left = convertBSTtoAVL(root->left);
    root->right = convertBSTtoAVL(root->right);

    updateHeight(root);
    int bf = getBalance(root);

    if(bf>1 && getBalance(root->left)>=0){
        return rightRotate(root);
    }
    if(bf>1 && getBalance(root->left)<0){
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if(bf<-1 && getBalance(root->right)<=0){
        return leftRotate(root);
    }
    if(bf<-1 && getBalance(root->right)>0){
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void printBF(Node* root){
    if(root==NULL){
        return;
    }
    printBF(root->left);
    cout<<root->moduleId<<" BF:"<<getBalance(root)<<" ";
    printBF(root->right);
}

void inorder(Node* root){
    if(root==NULL){
        return;
    }
    inorder(root->left);
    cout<<root->moduleId<<" ";
    inorder(root->right);
}

void levelOrder(Node* root){
    if(root==NULL){
        return;
    }

    Queue q;
    q.push(root);

    while(!q.isEmpty()){
        Node* curr = q.pop();
        cout<<curr->moduleId<<" ";
        if(curr->left!=NULL){
            q.push(curr->left);
        }
        if(curr->right!=NULL){
            q.push(curr->right);
        }
    }
}

void checkSorted(Node* root, int& prev, bool& first, bool& ok){
    if(root==NULL){
        return;
    }
    checkSorted(root->left, prev, first, ok);
    if(!first && prev>=root->moduleId){
        ok = false;
    }
    prev = root->moduleId;
    first = false;
    checkSorted(root->right, prev, first, ok);
}

void checkBalances(Node* root, bool& ok){
    if(root==NULL){
        return;
    }
    int bf = getBalance(root);
    if(bf<-1 || bf>1){
        ok = false;
    }
    checkBalances(root->left, ok);
    checkBalances(root->right, ok);
}

int countNodes(Node* root){
    if(root==NULL){
        return 0;
    }
    return 1+countNodes(root->left)+countNodes(root->right);
}

int main(){
    Node* root = NULL;

    int vals[10] = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10};
    for(int i=0;i<10;i++){
        root = insertBST(root, vals[i]);
    }

    cout<<"Initial BST Height: "<<getHeight(root)<<endl;
    cout<<"Initial BST BFs: ";
    printBF(root);
    cout<<endl<<endl;

    root = convertBSTtoAVL(root);

    cout<<"Final AVL Height: "<<getHeight(root)<<endl;
    cout<<"Final AVL BFs: ";
    printBF(root);
    cout<<endl;

    cout<<"Inorder: ";
    inorder(root);
    cout<<endl;

    cout<<"Level-Order: ";
    levelOrder(root);
    cout<<endl<<endl;

    int prev = 0;
    bool first = true;
    bool sortedOk = true;
    bool bfOk = true;

    checkSorted(root, prev, first, sortedOk);
    checkBalances(root, bfOk);

    cout<<"Inorder sorted: ";
    if(sortedOk){
        cout<<"Yes"<<endl;
    }else{
        cout<<"No"<<endl;
    }

    cout<<"All BFs in [-1,0,1]: ";
    if(bfOk){
        cout<<"Yes"<<endl;
    }else{
        cout<<"No"<<endl;
    }

    cout<<"Total nodes: "<<countNodes(root)<<endl;

    return 0;
}