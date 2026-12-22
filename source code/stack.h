#pragma once

template <class T>
class Stack {
private:
    static const int CAPACITY = 100;
    T items[CAPACITY];
    int count = 0;

public:
    bool empty() const;
    void push(T value);
    bool pop(T& value);
};
