#pragma once

#include "library.h"
#include "playlist.h"
#include "project_limits.h"

#include <string>

// Owns playlists and handles playlist actions and playlist.txt.
class PlaylistManager {
private:
    Library& library;
    Playlist playlists[MAX_PLAYLISTS];
    int playlistCount;
    std::string fileName;

    int choosePlaylist();
    void printPlaylist(int index) const;
    void addSongToPlaylist(int index);

public:
    PlaylistManager(Library& library, const std::string& fileName);
    void load();
    void save() const;
    void createPlaylist();
    void addSong();
    void deleteSong();
    void displayPlaylist();
    void countSongs();
    void traversePlaylist();
    void managePlaylist();
};
