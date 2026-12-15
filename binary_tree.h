#pragma once

#include "project_limits.h"

// Array-based binary tree, filled one level at a time from left to right.
template <class T>
class BinaryTree {
private:
    // The children of item i are stored at 2*i+1 and 2*i+2.
    T items[MAX_SONGS];
    int itemCount;
    void addToOrder(int index, int order, T result[], int& resultCount) const;
public:
    BinaryTree();
    // Returns false when the fixed-size tree is full.
    bool add(const T& item);
    // Order values: 1 = preorder, 2 = inorder, 3 = postorder.
    int getOrder(int order, T result[]) const;
};
