
#include <iostream>
using namespace std;

struct TNODE {
	int key;
	TNODE* pLeft;
	TNODE* pRight;
};
typedef TNODE* TREE;


void CreateEmptyTree(TREE &T) {
	T = NULL;
}
TNODE* CreateTNode(int x) {
	TNODE *p=new TNODE; //cấp phát vùng nhớ động
	p->key = x; //gán trường dữ liệu của node = x
	p->pLeft = NULL;
	p->pRight = NULL;
	return p;
}
int Insert(TREE &T, TNODE *p) {
	if (T) {
		if (T->key == p->key) return 0;
		if (T->key > p->key)
			return Insert(T->pLeft, p);
		return Insert(T->pRight, p);
	}
	T = p;
	return 1;
}

void CreateTree(TREE &T) {
	int x;
	while (cin >> x && x != -1) {
		TNODE *p = CreateTNode(x);
		if (!Insert(T, p))
			delete p;
	}
}

void FindSiblings(TREE T, int x) {
	if (T == NULL) {
		cout << "Empty Tree.";
		return;
	}
	if (T->key == x) {
		cout << x << " is Root.";
		return;
	}

	TNODE *cha = NULL, *p = T;
	while (p != NULL && p->key != x) {
		cha = p;
		p = x < p->key ? p->pLeft : p->pRight;
	}

	if (p == NULL)
		cout << "Not found " << x << ".";
	else if (cha->pLeft == NULL || cha->pRight == NULL)
		cout << x << " has no siblings.";
	else
		cout << cha->pLeft->key << " and " << cha->pRight->key << " are siblings.";
}




int main() {
	TREE T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);

	int x;
	cin >> x;

	FindSiblings(T, x);

	return 0;
}
