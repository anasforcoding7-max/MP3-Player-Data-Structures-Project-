#pragma once

#include "project_limits.h"

#include <string>

// Fixed-size stack. Position zero from getRecent is the newest item.
template <class T>
class Stack {
private:
    T items[MAX_HISTORY];
    int itemCount;
public:
    Stack();
    // When full, push removes the oldest item before adding the new one.
    void push(const T& item);
    bool getRecent(int position, T& item) const;
};
