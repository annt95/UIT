
#include <iostream>
#include <queue>
using namespace std;

struct TNODE {
	int key;
	TNODE* pLeft;
	TNODE* pRight;
};
typedef TNODE* TREE;


void InsertNode(TREE &T, int x) {
	if (T == NULL) {
		T = new TNODE;
		T->key = x;
		T->pLeft = T->pRight = NULL;
		return;
	}
	if (x < T->key) InsertNode(T->pLeft, x);
	else if (x > T->key) InsertNode(T->pRight, x);
	// trung khoa: bo qua
}

void CreateTree(TREE &T) {
	int x;
	while (cin >> x && x != -1) {
		InsertNode(T, x);
	}
}

void PrintTreeBFS(TREE T) {
	if (T == NULL) {
		cout << "Empty Tree.";
		return;
	}
	queue<TNODE*> q;
	q.push(T);
	while (!q.empty()) {
		int n = q.size(); // so node cua muc hien tai
		for (int i = 0; i < n; i++) {
			TNODE* u = q.front(); q.pop();
			if (i > 0) cout << " ";
			cout << u->key;
			if (u->pLeft) q.push(u->pLeft);
			if (u->pRight) q.push(u->pRight);
		}
		cout << endl;
	}
}






int main() {
	TNODE* T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);
	PrintTreeBFS(T);
	return 0;
}
