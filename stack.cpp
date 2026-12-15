#include "stack.h"

#include <string>

template <class T>
Stack<T>::Stack() : itemCount(0) {}

template <class T>
void Stack<T>::push(const T& item) {
    // Keep the newest MAX_HISTORY entries by dropping the oldest when full.
    if (itemCount == MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; ++i) items[i - 1] = items[i];
        --itemCount;
    }
    items[itemCount] = item;
    ++itemCount;
}

// Position zero means the top of the stack; larger positions go back in time.
template <class T>
bool Stack<T>::getRecent(int position, T& item) const {
    if (position < 0 || position >= itemCount) return false;
    item = items[itemCount - position - 1];
    return true;
}

// These are the two types used by the player.
template class Stack<int>;
template class Stack<std::string>;
