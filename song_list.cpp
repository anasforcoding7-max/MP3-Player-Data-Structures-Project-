#include "song_list.h"

SongList::Node::Node(int id) : songId(id), previous(nullptr), next(nullptr) {}

SongList::SongList() : first(nullptr), last(nullptr), songCount(0) {}

SongList::~SongList() {
    clear();
}

bool SongList::add(int songId) {
    if (songCount == MAX_SONGS) return false;
    for (Node* current = first; current != nullptr; current = current->next)
        if (current->songId == songId) return false;
    Node* node = new Node(songId);
    node->previous = last;
    if (last == nullptr) first = node;
    else last->next = node;
    last = node;
    ++songCount;
    return true;
}

bool SongList::get(int position, int& songId) const {
    if (position < 0 || position >= songCount) return false;
    Node* current = first;
    for (int i = 0; i < position; ++i) current = current->next;
    songId = current->songId;
    return true;
}

bool SongList::remove(int position) {
    if (position < 0 || position >= songCount) return false;
    Node* current = first;
    for (int i = 0; i < position; ++i) current = current->next;
    // Repair both links around the removed node, including list endpoints.
    if (current->previous == nullptr) first = current->next;
    else current->previous->next = current->next;
    if (current->next == nullptr) last = current->previous;
    else current->next->previous = current->previous;
    delete current;
    --songCount;
    return true;
}

int SongList::size() const { return songCount; }

void SongList::clear() {
    Node* current = first;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    first = nullptr;
    last = nullptr;
    songCount = 0;
}

// Take ownership of another list's nodes; leave the source empty.
void SongList::moveFrom(SongList& other) {
    if (this == &other) return;
    clear();
    first = other.first;
    last = other.last;
    songCount = other.songCount;
    other.first = nullptr;
    other.last = nullptr;
    other.songCount = 0;
}
