
#include <iostream>
#include <queue>
using namespace std;

struct TNODE {
    int key;
    TNODE* pLeft;
    TNODE* pRight;
};
typedef TNODE* TREE;

TNODE* CreateNode(int x) {
    TNODE* p = new TNODE;
    p->key = x;
    p->pLeft = NULL;
    p->pRight = NULL;
    return p;
}

void InsertNode(TREE& T, int x) {
    if (T == NULL) {
        T = CreateNode(x);
        return;
    }
    if (x < T->key) InsertNode(T->pLeft, x);
    else if (x > T->key) InsertNode(T->pRight, x);
}

void CreateTree(TREE& T)
{
    int x;
    while (cin >> x && x != -1) {
        InsertNode(T, x);
    }
}

void PrintLevel(TREE T, int x, int& level) {
    if (T == NULL) return;
    queue<TNODE*> q;
    q.push(T);
    int currentLevel = 0;
    while (!q.empty()) {
        int size = q.size();
        for (int i = 0; i < size; i++) {
            TNODE* node = q.front();
            q.pop();
            if (node->key == x) {
                level = currentLevel;
                return;
            }
            if (node->pLeft) q.push(node->pLeft);
            if (node->pRight) q.push(node->pRight);
        }
        currentLevel++;
    }
}

int main() {
    TNODE* T;
    int x, level=-1;

    cin >> x;

    T = NULL;
    CreateTree(T);

    if(T==NULL) cout << "Empty Tree.";
    else {
        PrintLevel(T, x, level);
        cout << level;
    }
    return 0;
}

