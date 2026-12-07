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

int CountNodesWithTwoChildren(NODE* root) {
	if (root == NULL) return 0;
	int count = (root->left != NULL && root->right != NULL) ? 1 : 0;
	return count + CountNodesWithTwoChildren(root->left)
			+ CountNodesWithTwoChildren(root->right);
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

	cout << CountNodesWithTwoChildren(root);
	DeleteTree(root);
	return 0;
}
