
#include <iostream>
#include <string>
#include <vector>

using namespace std;


struct NODE {
    int key;
    NODE *pNext;
};

struct LIST {
    NODE * pHead, *pTail;
};

struct HASHTABLE {
    int M; // Kich thuoc bang bam
    int n; // so phan tu hien tai trong bang bam
    vector<LIST> table;
};

int HF(HASHTABLE ht, int key) { return key % ht.M; }

NODE* CreateNode(int key) {
    NODE *p = new NODE;
    if (p == NULL) return NULL;
    p->key = key;
    p->pNext = NULL;
    return p;
}

void CreateEmptyList(LIST &l) {
    l.pHead = l.pTail = NULL;
}

void AddTail(LIST &l, int key)
{
    NODE *p = CreateNode(key);
    if (l.pHead == NULL) {
        l.pHead = l.pTail = p;
    } else {
        l.pTail->pNext = p;
        l.pTail = p;
    }
}

void CreateHashTable(HASHTABLE &ht) {
    cin >> ht.M;
    ht.n = 0;
    ht.table.resize(ht.M);
    for (int i = 0; i < ht.M; i++) {
        CreateEmptyList(ht.table[i]);
    }

    int x;
    while (cin >> x && x != -1) {
        int index = HF(ht, x);
        AddTail(ht.table[index], x);
        ht.n++;
    }
}

void Traverse(HASHTABLE ht) {
    for (int i = 0; i < ht.M; i++) {
        cout << i;
        NODE *p = ht.table[i].pHead;
        while (p != NULL) {
            cout << " --> " << p->key;
            p = p->pNext;
        }
        cout << endl;
    }
}

int main(){
    HASHTABLE H;
    CreateHashTable(H);
    Traverse(H);

    return 0;
}
