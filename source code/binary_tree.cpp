#include "binary_tree.h"

// For a parent at i, the children are at 2*i + 1 and 2*i + 2.
// All recursive calls share position so they fill the next free result slot.

template <class T>
void BinaryTree<T>::preorder(int i, T result[], int& position) const {
    if (i >= count) return;

    result[position] = items[i];
    position++;
    preorder(2 * i + 1, result, position);
    preorder(2 * i + 2, result, position);
}

template <class T>
void BinaryTree<T>::inorder(int i, T result[], int& position) const {
    if (i >= count) return;

    inorder(2 * i + 1, result, position);
    result[position] = items[i];
    position++;
    inorder(2 * i + 2, result, position);
}

template <class T>
void BinaryTree<T>::postorder(int i, T result[], int& position) const {
    if (i >= count) return;

    postorder(2 * i + 1, result, position);
    postorder(2 * i + 2, result, position);
    result[position] = items[i];
    position++;
}

template <class T>
void BinaryTree<T>::add(T value) {
    if (count == MAX_SONGS) return;
    items[count] = value;
    count++;
}

template <class T>
void BinaryTree<T>::traverse(int order, T result[]) const {
    int position = 0;
    switch (order) {
        case 1: preorder(0, result, position); break;
        case 2: inorder(0, result, position); break;
        case 3: postorder(0, result, position); break;
    }
}

template class BinaryTree<int>;
