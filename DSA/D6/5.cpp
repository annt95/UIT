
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
	bool first = true;
	while (!q.empty()) {
		TNODE* u = q.front(); q.pop();
		if (!first) cout << " ";
		cout << u->key;
		first = false;
		if (u->pLeft) q.push(u->pLeft);
		if (u->pRight) q.push(u->pRight);
	}
}



int main() {
	TNODE* T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);
	PrintTreeBFS(T);
	return 0;
}
