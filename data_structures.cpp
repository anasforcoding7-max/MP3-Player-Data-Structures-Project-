#include "data_structures.h"

#include "player.h"

SongList::~SongList() { clear(); }

void SongList::add(int id) {
    Node *node = new Node(id);
    node->prev = last;
    if (last) last->next = node;
    else first = node;
    last = node;
}

bool SongList::contains(int id) const {
    for (Node *node = first; node; node = node->next) if (node->id == id) return true;
    return false;
}

int SongList::get(int position) const {
    Node *node = first;
    while (position-- > 0 && node) node = node->next;
    return node ? node->id : -1;
}

void SongList::clear() {
    while (first) {
        Node *node = first;
        first = first->next;
        delete node;
    }
    last = nullptr;
}

void SongList::moveFrom(SongList& other) {
    clear();
    first = other.first;
    last = other.last;
    other.first = other.last = nullptr;
}

bool SongList::remove(int position) {
    if (position < 0) return false;
    Node *node = first;
    while (position-- > 0 && node) node = node->next;
    if (!node) return false;
    if (node->prev) node->prev->next = node->next;
    else first = node->next;
    if (node->next) node->next->prev = node->prev;
    else last = node->prev;
    delete node;
    return true;
}

template <class T>
void Tree<T>::print(Node *node, int order) const {
    if (!node) return;
    if (order == 1) showSong(node->value);
    print(node->left, order);
    if (order == 2) showSong(node->value);
    print(node->right, order);
    if (order == 3) showSong(node->value);
}

template <class T>
void Tree<T>::clear(Node *node) {
    if (node) {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

template <class T> Tree<T>::~Tree() { clear(root); }
template <class T> void Tree<T>::add(T value) {
    Node *node = new Node(value);
    if (!root) { root = node; return; }
    Node *nodes[MAX_SONGS];
    int first = 0, last = 0;
    nodes[last++] = root;
    while (first < last) {
        Node *parent = nodes[first++];
        if (!parent->left) { parent->left = node; return; }
        nodes[last++] = parent->left;
        if (!parent->right) { parent->right = node; return; }
        nodes[last++] = parent->right;
    }
}
template <class T> void Tree<T>::display(int order) const { print(root, order); }

template class Tree<int>;
