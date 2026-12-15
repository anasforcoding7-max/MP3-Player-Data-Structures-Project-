#pragma once

#include "project_limits.h"
#include "song.h"

#include <string>

// Stores songs and handles musics.txt.
class Library {
private:
    Song songs[MAX_SONGS];
    int songCount;
    std::string fileName;

    bool parseNumber(const std::string& text, int& number) const;

public:
    explicit Library(const std::string& fileName);
    void load();
    void save() const;
    int size() const;
    Song& songAt(int index);
    const Song* find(int id) const;
    void show(int id) const;
    void showAll() const;
};
