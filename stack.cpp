#include "stack.h"
#include <string>

template <class T>
bool Stack<T>::empty() const {
    return count == 0;
}

template <class T>
void Stack<T>::push(T value) {
    if (count == CAPACITY) return;
    items[count] = value;
    count++;
}

template <class T>
bool Stack<T>::pop(T& value) {
    if (empty()) return false;

    count--;
    value = items[count];
    return true;
}

template class Stack<std::string>;
