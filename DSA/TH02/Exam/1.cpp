#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *pNext;
};

struct LIST {
    Node* head;
    Node* tail;
};

void CreateEmptyList(LIST& L)
{
    L.head = nullptr;
    L.tail = nullptr;
}
Node *createNode(int x) {
    Node* p = new Node;
    p->key = x;
    p->pNext = nullptr;
    return p;
}

void AddTail(LIST& l, Node* p) {
    if (l.head == nullptr) {
        l.head = l.tail = p;
    } else {
        l.tail->pNext = p;
        l.tail = p;
    }
}

void CreateList(LIST& l) {
    int x;
    while (cin >> x && x != -1) {
        AddTail(l, createNode(x));
    }
}

void RemoveHead(LIST& L) {
    if (L.head == nullptr) {
        return;
    }
    Node* p = L.head;
    L.head = p->pNext;

    if (L.head == nullptr) {
        L.tail = nullptr;
    }
    delete p;
}

void PrintList(LIST L) {
    if (L.head == nullptr)
    {
        cout << "Empty List." << endl;
        return;
    }
    for (Node* p = L.head; p != nullptr; p = p->pNext)
    {
        cout << p->key;
        if (p->pNext != nullptr) cout << " ";
        else cout << endl;
    }
}

int main() {
    LIST L;
    CreateEmptyList(L);

    CreateList(L);
    RemoveHead(L);
    PrintList(L);

    return 0;
}
