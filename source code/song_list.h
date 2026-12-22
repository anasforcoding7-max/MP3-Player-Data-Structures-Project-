#pragma once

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

    SongNode* nodeAt(int position) const;
    bool contains(int songIndex) const;

public:
    ~SongList();
    SongNode* first() const;
    int size() const;
    bool append(int songIndex);
    bool insert(int songIndex, int position);
    bool remove(int position);
};
