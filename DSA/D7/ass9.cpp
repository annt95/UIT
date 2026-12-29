
#include <iostream>
using namespace std;

struct TNODE {
	int key;
	TNODE* pLeft;
	TNODE* pRight;
};
typedef TNODE* TREE;

void CreateTree(TREE &T) {
	int x;
	while (cin >> x && x != -1) {
		TREE *p = &T;
		while (*p != NULL && (*p)->key != x)
			p = x < (*p)->key ? &(*p)->pLeft : &(*p)->pRight;
		if (*p == NULL) // bo qua gia tri trung
			*p = new TNODE{x, NULL, NULL};
	}
}

int DemNode(TREE T) {
	if (T == NULL)
		return 0;
	return 1 + DemNode(T->pLeft) + DemNode(T->pRight);
}

// Duyet LRN: xet xong ca 2 cay con roi moi xet nut hien tai
void DuyetCay(TREE T, bool &daXuat) {
	if (T == NULL)
		return;
	DuyetCay(T->pLeft, daXuat);
	DuyetCay(T->pRight, daXuat);
	if (DemNode(T->pLeft) - DemNode(T->pRight) == 1) {
		if (daXuat)
			cout << ' ';
		cout << T->key;
		daXuat = true;
	}
}

void TongSoNodeTrai_LonHon_TongSoNodePhai_1dv(TREE T) {
	bool daXuat = false;
	DuyetCay(T, daXuat);
}


int main() {
	TREE T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)

	CreateTree(T);

	if(T==NULL) cout << "Empty Tree.";
	else TongSoNodeTrai_LonHon_TongSoNodePhai_1dv(T);

	return 0;
}
