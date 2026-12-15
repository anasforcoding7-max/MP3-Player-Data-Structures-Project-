#include "binary_tree.h"

template <class T>
BinaryTree<T>::BinaryTree() : itemCount(0) {}

template <class T>
bool BinaryTree<T>::add(const T& item) {
    if (itemCount == MAX_SONGS) return false;
    items[itemCount++] = item;
    return true;
}

template <class T>
void BinaryTree<T>::addToOrder(int index, int order, T result[], int& resultCount) const {
    if (index >= itemCount) return;
    if (order == 1) result[resultCount++] = items[index];
    addToOrder(index * 2 + 1, order, result, resultCount);
    if (order == 2) result[resultCount++] = items[index];
    addToOrder(index * 2 + 2, order, result, resultCount);
    if (order == 3) result[resultCount++] = items[index];
}

template <class T>
int BinaryTree<T>::getOrder(int order, T result[]) const {
    if (order < 1 || order > 3) return 0;
    int resultCount = 0;
    addToOrder(0, order, result, resultCount);
    return resultCount;
}

template class BinaryTree<int>;
