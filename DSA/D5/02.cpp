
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

bool searchNode(TREE T, int value) {
	if (T == NULL) return false;
	if (T->key == value) return true;
	if (value < T->key) return searchNode(T->pLeft, value);
	return searchNode(T->pRight, value);
}

int main() {
	TREE T;
	T = NULL;
	CreateTree(T);

	int x;
	cin >> x;
	if (searchNode(T, x)) cout << "true";
	else cout << "false";
	return 0;
}


