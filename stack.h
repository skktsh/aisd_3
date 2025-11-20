#ifndef STACK_H
#define STACK_H

#include <string>
#include <iostream>

#include "list.h"

template <typename Type>
class Stack {
private:
	List<Type> list;

public:
	Stack() = default;

	void push(Type value);
	bool isEmpty() const;
	Type pop();
	int length() const;
	Type getValue() const;

	~Stack() = default;
};

template <typename Type> void Stack<Type>::push(Type value) {
	list.add(value);
}

template <typename Type> bool Stack<Type>::isEmpty() const {
	return list.isEmpty();
}


template <typename Type> Type Stack<Type>::pop() {
	if (isEmpty()) {
		cout << "Stack is empty.";
	}

	int endIndex = list.getSize() - 1;
	return list.remove(endIndex);
}

template <typename Type> int Stack<Type>::length() const {
	return list.getSize();
}

template <typename Type> Type Stack<Type>::getValue() const {
	if (isEmpty()) {
		cout << "Stack is empty.";
	}

	int endIndex = list.getSize() - 1;
	return list.get(endIndex);
}

#endif // STACK_H
