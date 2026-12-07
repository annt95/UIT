#include <iostream>
using namespace std;

struct NODE {
	int key;
	NODE* left;
	NODE* right;
};

NODE* CreateNode(int value) {
	NODE* node = new NODE;
	node->key = value;
	node->left = NULL;
	node->right = NULL;
	return node;
}

void Insert(NODE*& root, int value) {
	if (root == NULL) {
		root = CreateNode(value);
	} else if (value < root->key) {
		Insert(root->left, value);
	} else if (value > root->key) {
		Insert(root->right, value);
	}
}

NODE* FindMinimum(NODE* root) {
	if (root == NULL) return NULL;
	while (root->left != NULL) {
		root = root->left;
	}
	return root;
}

void DeleteTree(NODE*& root) {
	if (root == NULL) return;
	DeleteTree(root->left);
	DeleteTree(root->right);
	delete root;
	root = NULL;
}

int main() {
	NODE* root = NULL;
	int value;

	while (cin >> value && value != -1) {
		Insert(root, value);
	}

	NODE* minimum = FindMinimum(root);
	if (minimum == NULL) {
		cout << "Empty Tree.";
	} else {
		cout << minimum->key;
	}

	DeleteTree(root);
	return 0;
}
