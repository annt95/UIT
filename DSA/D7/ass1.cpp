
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
    vector<LIST*> table;
};

int HF(HASHTABLE ht, int key) { return key % ht.M; }



// Them key vao cuoi danh sach de giu dung thu tu nhap
void AddTail(LIST &l, int key) {
    NODE *p = new NODE{key, NULL};
    if (l.pHead == NULL)
        l.pHead = l.pTail = p;
    else {
        l.pTail->pNext = p;
        l.pTail = p;
    }
}

void Insert(HASHTABLE &ht, int key) {
    AddTail(*ht.table[HF(ht, key)], key);
    ht.n++;
}

void CreateHashTable(HASHTABLE &ht) {
    cin >> ht.M;
    ht.n = 0;
    ht.table.resize(ht.M);
    for (int i = 0; i < ht.M; i++)
        ht.table[i] = new LIST{NULL, NULL};

    int key;
    while (cin >> key && key != -1)
        Insert(ht, key);
}

void Traverse(HASHTABLE ht) {
    for (int i = 0; i < ht.M; i++) {
        cout << i;
        for (NODE *p = ht.table[i]->pHead; p != NULL; p = p->pNext)
            cout << " --> " << p->key;
        cout << endl;
    }
}


int main(){
    HASHTABLE H;
    CreateHashTable(H);
    Traverse(H);

    return 0;
}
