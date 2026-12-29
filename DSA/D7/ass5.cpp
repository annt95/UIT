#include <iostream>
using namespace std;

struct NODE {
    int key;
    NODE *pNext;
};

struct LIST {
    NODE *pHead, *pTail;
};

void CreateEmptyList(LIST &L) {
    L.pHead = L.pTail = NULL;
}

void AddTail(LIST &L, int key) {
    NODE *p = new NODE{key, NULL};
    if (L.pHead == NULL)
        L.pHead = L.pTail = p;
    else {
        L.pTail->pNext = p;
        L.pTail = p;
    }
}

void CreateList(LIST &L) {
    int x;
    while (cin >> x && x != -1)
        AddTail(L, x);
}

void Remove_k_th(LIST &L, int k) {
    NODE *q = NULL, *p = L.pHead;
    for (int i = 1; i < k && p != NULL; i++) {
        q = p;
        p = p->pNext;
    }
    if (p == NULL) 
        return;

    if (q == NULL)
        L.pHead = p->pNext;
    else
        q->pNext = p->pNext;
    if (p == L.pTail)
        L.pTail = q;
    delete p;
}

void PrintList(LIST L) {
    if (L.pHead == NULL) {
        cout << "Empty List.";
        return;
    }
    for (NODE *p = L.pHead; p != NULL; p = p->pNext) {
        cout << p->key;
        if (p->pNext != NULL)
            cout << ' ';
    }
}

int main() {
    LIST L;
	int k;
	CreateEmptyList(L);

	CreateList(L);
	std::cin >> k;
	Remove_k_th(L, k);
    PrintList(L);

    return 0;
}
