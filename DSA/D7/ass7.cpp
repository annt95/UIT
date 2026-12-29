#include <iostream>
using namespace std;

struct NODE {
    int key;
    NODE *pLeft, *pRight;
};

typedef NODE *TREE;

void KhoiTaoCay(TREE &root) {
    root = NULL;
}

void ThemNut(TREE &root, int x) {
    TREE *p = &root;
    while (*p != NULL) {
        if (x < (*p)->key)
            p = &(*p)->pLeft;
        else
            p = &(*p)->pRight;
    }
    *p = new NODE{x, NULL, NULL};
}

void TaoCay(TREE &root, int n) {
    int x;
    for (int i = 0; i < n; i++) {
        cin >> x;
        ThemNut(root, x);
    }
}

int TimMuc(TREE root, int x) {
    int muc = 0;
    while (root != NULL) {
        if (x == root->key)
            return muc;
        root = x < root->key ? root->pLeft : root->pRight;
        muc++;
    }
    return -1;
}

void GiaiPhongCay(TREE &root) {
    if (root == NULL)
        return;
    GiaiPhongCay(root->pLeft);
    GiaiPhongCay(root->pRight);
    delete root;
    root = NULL;
}

int main() {
    TREE root;
    int n, x;

    KhoiTaoCay(root);
    cin >> n;
    TaoCay(root, n);
    cin >> x;

    cout << TimMuc(root, x);

    GiaiPhongCay(root);
    return 0;
}
