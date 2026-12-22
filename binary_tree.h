#pragma once
#include "song.h"

template <class T>
class BinaryTree {
private:
    T items[MAX_SONGS];
    int count = 0;

    void preorder(int i, T result[], int& position) const;
    void inorder(int i, T result[], int& position) const;
    void postorder(int i, T result[], int& position) const;

public:
    void add(T value);
    void traverse(int order, T result[]) const;
};
