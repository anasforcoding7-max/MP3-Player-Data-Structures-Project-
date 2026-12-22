#include "binary_tree.h"

// The left child is at 2*i + 1 and the right child is at 2*i + 2.
// Once i reaches count, that branch has no more nodes.
// Preorder records the root before visiting either subtree.
template <class T>
void BinaryTree<T>::preorder(int i, T result[], int& position) const {
    if (i >= count) return;

    result[position] = items[i];
    position++;
    preorder(2 * i + 1, result, position);
    preorder(2 * i + 2, result, position);
}

// Inorder records the root between the left and right subtrees.
template <class T>
void BinaryTree<T>::inorder(int i, T result[], int& position) const {
    if (i >= count) return;

    inorder(2 * i + 1, result, position);
    result[position] = items[i];
    position++;
    inorder(2 * i + 2, result, position);
}

// Postorder records the root after both subtrees.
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

// Generate the integer tree here because shuffle stores library indexes.
template class BinaryTree<int>;
