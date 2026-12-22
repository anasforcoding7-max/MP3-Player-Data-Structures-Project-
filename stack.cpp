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

    // count is the next free slot, so step back one slot to reach the top.
    count--;
    value = items[count];
    return true;
}

// The template definitions live in this .cpp, so generate the string stack here.
template class Stack<std::string>;
