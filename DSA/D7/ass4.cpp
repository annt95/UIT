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

void Print_Middle(LIST L) {
    if (L.pHead == NULL) {
        cout << "Empty List.";
        return;
    }

    // fast di 2 buoc, slow di 1 buoc: fast toi cuoi thi slow o giua
    NODE *slow = L.pHead, *fast = L.pHead;
    while (fast->pNext != NULL && fast->pNext->pNext != NULL) {
        slow = slow->pNext;
        fast = fast->pNext->pNext;
    }
    cout << slow->key;
}


int main() {
    LIST L;
	CreateEmptyList(L);

	CreateList(L);
    Print_Middle(L);

    return 0;
}
