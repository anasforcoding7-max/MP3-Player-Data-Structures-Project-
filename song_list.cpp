#include "song_list.h"

SongNode* SongList::nodeAt(int position) const {
    SongNode* current = head;
    for (int i = 1; i < position; i++) {
        current = current->next;
    }
    return current;
}

SongList::~SongList() {
    // Removing the first node moves head forward and leaves the library untouched.
    while (head != nullptr) {
        remove(1);
    }
}

SongNode* SongList::first() const {
    return head;
}

int SongList::size() const {
    return count;
}

bool SongList::contains(int songIndex) const {
    SongNode* current = head;
    while (current != nullptr) {
        if (current->songIndex == songIndex) return true;
        current = current->next;
    }
    return false;
}

bool SongList::append(int songIndex) {
    return insert(songIndex, count + 1);
}

bool SongList::insert(int songIndex, int position) {
    if (position < 1 || position > count + 1) return false;
    if (songIndex < 0 || contains(songIndex)) return false;

    // At the end, the old tail is the left neighbour and there is no right one.
    SongNode* left = tail;
    SongNode* right = nullptr;
    if (position <= count) {
        right = nodeAt(position);
        left = right->previous;
    }

    // Point the new node at both neighbours, then make them point back to it.
    SongNode* node = new SongNode{songIndex, left, right};
    if (left == nullptr) head = node;
    else left->next = node;

    if (right == nullptr) tail = node;
    else right->previous = node;

    count++;
    return true;
}

bool SongList::remove(int position) {
    if (position < 1 || position > count) return false;

    SongNode* node = nodeAt(position);
    SongNode* left = node->previous;
    SongNode* right = node->next;

    // Link the two neighbours, or update the head or tail at an end.
    if (left == nullptr) head = right;
    else left->next = right;

    if (right == nullptr) tail = left;
    else right->previous = left;

    delete node;
    count--;
    return true;
}
