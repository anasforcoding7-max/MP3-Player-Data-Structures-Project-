#pragma once
#include "song.h"

// Store the root at 0, then fill each level from left to right.
template <class T>
class BinaryTree {
private:
    T items[MAX_SONGS];
    int count = 0;

    // i selects a tree node. Recursive calls share position by reference
    // so each song goes into the next free slot in the result.
    void preorder(int i, T result[], int& position) const;
    void inorder(int i, T result[], int& position) const;
    void postorder(int i, T result[], int& position) const;

public:
    void add(T value);
    // The menu uses 1 for preorder, 2 for inorder and 3 for postorder.
    void traverse(int order, T result[]) const;
};
