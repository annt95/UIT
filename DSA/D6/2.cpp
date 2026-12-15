
#include <iostream>
using namespace std;

struct TNODE {
	int key;
	TNODE* pLeft;
	TNODE* pRight;
};
typedef TNODE* TREE;

bool InsertNode(TREE &T, int value) {
	if (T == NULL) {
		T = new TNODE;
		T->key = value;
		T->pLeft = NULL;
		T->pRight = NULL;
		return true;
	}

	TREE current = T;
	while (true) {
		if (value == current->key) {
			return false;
		}

		TREE* next = value < current->key
			? &current->pLeft
			: &current->pRight;
		if (*next == NULL) {
			*next = new TNODE;
			(*next)->key = value;
			(*next)->pLeft = NULL;
			(*next)->pRight = NULL;
			return true;
		}
		current = *next;
	}
}

void CreateTree(TREE &T) {
	int value;
	while (cin >> value && value != -1) {
		InsertNode(T, value);
	}
}

void CountNode(TREE T, int &count) {
	if (T != NULL) {
		++count;
		CountNode(T->pLeft, count);
		CountNode(T->pRight, count);
	}
}




int main() {
	TREE T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);

	int count=0;
	CountNode(T, count);
	cout << count;
	return 0;
}
