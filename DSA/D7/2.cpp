#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *left, *right;
};

Node* createNode(int x) {
    Node* p = new Node;
    p->key = x;
    p->left = p->right = nullptr;
    return p;
}

void insert(Node*& root, int x) {
    if (root == nullptr) { root = createNode(x); return; }
    if (x < root->key) insert(root->left, x);
    else if (x > root->key) insert(root->right, x);
}

// Tìm phần tử thế mạng: nhỏ nhất bên phải (trái nhất của cây con phải)
void replaceNode(Node*& p, Node*& q) {
    if (q->left != nullptr) replaceNode(p, q->left);
    else {
        p->key = q->key;
        p = q;          // p trỏ tới nút cần delete
        q = q->right;   // nối con phải của q lên
    }
}

void deleteNode(Node*& root, int x) {
    if (root == nullptr) return;
    if (x < root->key) deleteNode(root->left, x);
    else if (x > root->key) deleteNode(root->right, x);
    else {
        Node* p = root;
        if (root->left == nullptr) root = root->right;
        else if (root->right == nullptr) root = root->left;
        else replaceNode(p, root->right);
        delete p;
    }
}

void NLR(Node* root) {
    if (!root) return;
    cout << root->key << " ";
    NLR(root->left);
    NLR(root->right);
}

void LNR(Node* root) {
    if (!root) return;
    LNR(root->left);
    cout << root->key << " ";
    LNR(root->right);
}

void freeTree(Node*& root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
    root = nullptr;
}

int main() {
    Node* root = nullptr;
    int a[] = {30, 10, 40, 3, 16, 35, 45, 0, 9, 11, 20, 38,
               6, 14, 17, 21, 37, 39, 5, 8, 13, 15};
    for (int x : a) insert(root, x);

    cout << "NLR truoc khi xoa: "; NLR(root); cout << endl;
    deleteNode(root, 10);
    cout << "NLR sau khi xoa 10: "; NLR(root); cout << endl;
    cout << "LNR: "; LNR(root); cout << endl;

    freeTree(root);
    return 0;
}
