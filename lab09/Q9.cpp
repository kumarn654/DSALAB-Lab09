#include <iostream>
using namespace std;

class Node{
public:
    int id;
    Node* left;
    Node* right;
    int height;

    Node(int val){
        id = val;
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

Node* rebalanceNode(Node* root){
    if(root==NULL){
        return NULL;
    }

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

Node* insertAVL(Node* root, int val){
    if(root==NULL){
        return new Node(val);
    }

    if(val<root->id){
        root->left = insertAVL(root->left, val);
    }else if(val>root->id){
        root->right = insertAVL(root->right, val);
    }else{
        return root;
    }

    return rebalanceNode(root);
}

Node* search(Node* root, int key){
    if(root==NULL || root->id==key){
        return root;
    }

    if(key<root->id){
        return search(root->left, key);
    }else{
        return search(root->right, key);
    }
}

Node* getMinNode(Node* curr){
    while(curr!=NULL && curr->left!=NULL){
        curr = curr->left;
    }
    return curr;
}

Node* deleteAVL(Node* root, int targetId){
    if(root==NULL){
        return NULL;
    }

    if(targetId<root->id){
        root->left = deleteAVL(root->left, targetId);
    }else if(targetId>root->id){
        root->right = deleteAVL(root->right, targetId);
    }else{
        if(root->left==NULL){
            Node* temp = root->right;
            delete root;
            return temp;
        }else if(root->right==NULL){
            Node* temp = root->left;
            delete root;
            return temp;
        }else{
            Node* succ = getMinNode(root->right);
            root->id = succ->id;
            root->right = deleteAVL(root->right, succ->id);
        }
    }

    return rebalanceNode(root);
}

void collectLeaves(Node* root, int leaves[], int& count){
    if(root==NULL){
        return;
    }
    collectLeaves(root->left, leaves, count);
    if(root->left==NULL && root->right==NULL){
        leaves[count++] = root->id;
    }
    collectLeaves(root->right, leaves, count);
}

int getLeafNodesAscending(Node* root, int leaves[]){
    int count = 0;
    collectLeaves(root, leaves, count);
    return count;
}

Node* deleteLeavesGreaterThan60(Node* root){
    if(root==NULL){
        return NULL;
    }

    root->left = deleteLeavesGreaterThan60(root->left);
    root->right = deleteLeavesGreaterThan60(root->right);

    if(root->left==NULL && root->right==NULL && root->id>60){
        delete root;
        return NULL;
    }

    return rebalanceNode(root);
}

void inorder(Node* root){
    if(root==NULL){
        return;
    }
    inorder(root->left);
    cout<<root->id<<" ";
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
        cout<<curr->id<<" ";
        if(curr->left!=NULL){
            q.push(curr->left);
        }
        if(curr->right!=NULL){
            q.push(curr->right);
        }
    }
}

int main(){
    Node* root = NULL;

    int initVals[9] = {40, 20, 60, 10, 30, 50, 70, 25, 35};
    for(int i=0;i<9;i++){
        root = insertAVL(root, initVals[i]);
    }

    int keys[3] = {25, 55, 70};
    for(int i=0;i<3;i++){
        Node* found = search(root, keys[i]);
        if(found!=NULL){
            cout<<"Search "<<keys[i]<<": Found:"<<found->id<<" - "<<endl;
        }else{
            cout<<"Search "<<keys[i]<<": Not Found"<<endl;
        }
    }

    if(root!=NULL){
        root = deleteAVL(root, root->id);
    }

    int moreVals[5] = {15, 5, 65, 75, 80};
    for(int i=0;i<5;i++){
        root = insertAVL(root, moreVals[i]);
    }

    int leaves[100];
    int leafCount = getLeafNodesAscending(root, leaves);
    cout<<endl<<"Leaf nodes in ascending order: ";
    for(int i=0;i<leafCount;i++){
        cout<<leaves[i]<<" ";
    }
    cout<<endl;

    root = deleteLeavesGreaterThan60(root);

    cout<<endl<<"final updated tree: ";
    inorder(root);
    cout<<endl;

    cout<<"Final level order updated tree: ";
    levelOrder(root);
    cout<<endl;

    cout<<"Final Height: "<<getHeight(root)<<endl;

    return 0;
}