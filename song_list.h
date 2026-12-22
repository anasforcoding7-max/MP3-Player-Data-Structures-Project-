#pragma once

// A node stores a zero-based library index. Two playlists can refer to the
// same song and share its play count while keeping their own order.
struct SongNode {
    int songIndex;
    SongNode* previous;
    SongNode* next;
};

class SongList {
private:
    SongNode* head = nullptr;
    SongNode* tail = nullptr;
    int count = 0;

    // Playlist positions start at 1, as they do in the menu.
    SongNode* nodeAt(int position) const;
    bool contains(int songIndex) const;

public:
    ~SongList();
    SongNode* first() const;
    int size() const;
    bool append(int songIndex);
    // Position 1 inserts at the front. Position size() + 1 adds at the end.
    bool insert(int songIndex, int position);
    bool remove(int position);
};
