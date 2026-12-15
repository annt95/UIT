
#include <iostream>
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

void PrintTree(TREE T) {
	if (T == NULL) {
		cout << "Empty Tree.";
		return;
	}
	cout << T->key << " ";
	if (T->pLeft) PrintTree(T->pLeft);
	if (T->pRight) PrintTree(T->pRight);
}



int main() {
	TREE T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);
	PrintTree(T);
	return 0;
}
