#ifndef LIST_H
#define LIST_H

#include <semaphore.h>
#include <string>

using namespace std;

template <typename Type> class List {
public:
	struct Node {
		Type data;
		Node* prev;
		Node* next;

		Node(Type value) {
			data = value;
			prev = nullptr;
			next = nullptr;
		};
	};

	int getSize() const;
	void addIndex(int index, Type value);
	void add(Type value);
	Type get(int index) const;
	Type remove(int index);
	Type changeValue(int index, Type newValue);
	bool isEmpty() const;

	~List();

private:
	int size = 0;
	Node* head = nullptr;
	Node* tail = nullptr;
};


template <typename Type> int List<Type>::getSize() const {
	return size;
}

template <typename Type> void List<Type>::add(Type value) {
	Node* newNode = new Node(value);

	if (head == nullptr) {
		head = tail = newNode;
	}

	else {
		tail->next = newNode;
		newNode->prev = tail;
		tail = newNode;
	}
	size++;
}

template <typename Type> void List<Type>::addIndex(int index, Type value) {
	if (index < 0 || index > size) {
		cout << "Incorrect index. ";
	}

	if (index == size) {
		add(value);
		return;
	}

	if (index == 0) {
		Node* newNode = new Node(value);

		newNode->next = head;
		if (head != nullptr) {
			head->prev = newNode;
		}

		head = newNode;

		if (tail == nullptr) {
			tail = head;
		}

		size++;
		return;
	}
}

template <typename Type> Type List<Type>::get(int index) const {
	if (index < 0 || index >= size) {
		cout << "Incorrect index. ";
	}

	Node* current = head;
	for (int i = 0; i < index; i++) {
		current = current->next;
	}

	return current->data;
}

template <typename Type> Type List<Type>::remove(int index) {
	if (index < 0 || index >= size) {
		cout << "Incorrect index. ";
	}

	Node* current = head;
	for (int i = 0; i < index; i++) {
		current = current->next;
	}

	Type value = current->data;

	if (current->prev != nullptr) {
		current->prev->next = current->next;
	}
	else {
		head = current->next;
	}

	if (current->next != nullptr) {
		current->next->prev = current->prev;
	}
	else {
		tail = current->prev;
	}


	delete current;
	size--;
	return value;
}

template <typename Type> Type List<Type>::changeValue(int index, Type newValue) {
	if (index < 0 || index > size) {
		cout << "Incorrect index. ";
	}

	Node* current = head;
	for (int i = 0; i < index; i++) {
		current = current->next;
	}

	Type oldValue = current->data;
	current->data = newValue;
	return oldValue;
}

template <typename Type> bool List<Type>::isEmpty() const {
	return size == 0;
}

template <typename Type> List<Type>::~List() {
	Node* current = head;

	while (current != 0) {
		Node* next = current->next;
		delete current;
		current = next;
	}

	head = nullptr;
	tail = nullptr;
	size = 0;
}

#endif // LIST_H
