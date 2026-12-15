#pragma once

#include "project_limits.h"

// Stores playlist song IDs in the order they were added.
class SongList {
private:
    struct Node {
        int songId;
        Node* previous;
        Node* next;
        Node(int id);
    };
    Node* first;
    Node* last;
    int songCount;
public:
    SongList();
    ~SongList();
    // Returns false if the song is already listed or the list is full.
    bool add(int songId);
    // Positions start at zero. Returns false when the position is invalid.
    bool get(int position, int& songId) const;
    bool remove(int position);
    int size() const;
    void clear();
    // Transfers nodes without copying them, used when playlists are shifted.
    void moveFrom(SongList& other);
};
