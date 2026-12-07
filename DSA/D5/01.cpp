
#include <iostream>
using namespace std;

struct TNODE {
	int key;
	TNODE* pLeft;
	TNODE* pRight;
};
typedef TNODE* TREE;

TNODE* CreateNode(int value) {
	TNODE* node = new TNODE;
	node->key = value;
	node->pLeft = NULL;
	node->pRight = NULL;
	return node;
}

void Insert(TREE& T, int value) {
	if (T == NULL) {
		T = CreateNode(value);
	} else if (value < T->key) {
		Insert(T->pLeft, value);
	} else if (value > T->key) {
		Insert(T->pRight, value);
	}
}

void CreateTree(TREE& T) {
	int value;
	while (cin >> value && value != -1) {
		Insert(T, value);
	}
}

void PrintRNL(TREE T, bool& isFirst) {
	if (T == NULL) return;

	PrintRNL(T->pRight, isFirst);
	if (!isFirst) cout << ' ';
	cout << T->key;
	isFirst = false;
	PrintRNL(T->pLeft, isFirst);
}

void PrintTree(TREE T) {
	if (T == NULL) {
		cout << "Empty Tree.";
		return;
	}

	bool isFirst = true;
	PrintRNL(T, isFirst);
}

int main() {
	TREE T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);
	PrintTree(T);
	return 0;
}
