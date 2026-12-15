#pragma once

#include "library.h"
#include "stack.h"

#include <string>

// Handles searching, playing, history, and song sorting.
class Playback {
private:
    Library& library;
    Stack<std::string> searchHistory;
    Stack<int> recentlyPlayed;

    std::string lowerCase(std::string text) const;
    int searchSongs(Song* results[]);
    void sortByPlayCount(Song ordered[], bool mostPlayedFirst) const;

public:
    explicit Playback(Library& library);
    void search();
    void playSong();
    void showSearchHistory() const;
    void showLastPlayed() const;
    void sortSongs();
    void showTopFive() const;
};
