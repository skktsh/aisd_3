#ifndef AISD_3_QUEUE_H
#define AISD_3_QUEUE_H

#include "list.h"
#include <iostream>

using namespace std;

template <typename Type> class Queue {
private:
    List<Type> list;

    public:
    Queue() = default;
    void enqueue(Type newData);
    Type dequeue();
    bool isEmpty();
    Type getFront();
};

template<typename Type>
void Queue<Type>::enqueue(Type newData) {
    list.add(newData);
}

template<typename Type>
Type Queue<Type>::dequeue() {
    if (isEmpty()) {
        cout << "Stack is empty.";
    }

    return list.remove(0);
}

template<typename Type>
Type Queue<Type>::getFront() {
    if (isEmpty()) {
        cout << "Stack is empty.";
    }

    return list.get(0);
}

template<typename Type>
bool Queue<Type>::isEmpty() {
    return list.isEmpty();
}



#endif //AISD_3_QUEUE_H