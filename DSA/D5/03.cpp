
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

TNODE* FindMin(TREE T) {
	if (T == NULL) return NULL;
	while (T->pLeft != NULL) {
		T = T->pLeft;
	}
	return T;
}



int main() {
	TREE T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);

	if(T==NULL) cout << "Empty Tree.";
	else cout << FindMin(T)->key;
	return 0;
}
