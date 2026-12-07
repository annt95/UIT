#include <iostream>
using namespace std;

struct NODE {
	int data;
	NODE* next;
};

NODE* CreateNode(int value) {
	NODE* node = new NODE;
	node->data = value;
	node->next = NULL;
	return node;
}

void AddToTail(NODE*& head, NODE*& tail, int value) {
	NODE* node = CreateNode(value);
	if (head == NULL) {
		head = node;
	} else {
		tail->next = node;
	}
	tail = node;
}

int CountNodes(NODE* head) {
	int count = 0;
	for (NODE* current = head; current != NULL; current = current->next) {
		count++;
	}
	return count;
}

void DeleteList(NODE*& head) {
	while (head != NULL) {
		NODE* node = head;
		head = head->next;
		delete node;
	}
}

int main() {
	NODE* head = NULL;
	NODE* tail = NULL;
	int value;

	while (cin >> value && value != -1) {
		AddToTail(head, tail, value);
	}

	cout << CountNodes(head);
	DeleteList(head);
	return 0;
}
