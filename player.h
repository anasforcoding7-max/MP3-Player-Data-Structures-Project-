#pragma once

#include "song.h"
#include "song_list.h"
#include "stack.h"
#include <string>

// Each playlist links to the next one. Inside a playlist, each song node
// links to both its previous and next neighbours.
struct Playlist {
    std::string name;
    SongList songs;
    Playlist* next = nullptr;
};

std::string ask(std::string prompt);
std::string lowercase(std::string text);
int askNumber(std::string prompt);
void showSong(const Song& song);

class Player {
    friend class PlayerWindow; // The optional GUI uses the same library and playlists.
private:
    // Profiles share the catalog but keep separate playlists and play counts.
    std::string playlistFile;
    std::string playsFile;
    Song library[MAX_SONGS];
    int songCount = 0;
    Playlist* firstPlaylist = nullptr;
    // These reset each time the program starts.
    Stack<std::string> history;
    int playNumber = 0;  // Number of plays in this session, across all songs.
    int lastPlayed = -1; // Library index of the last song played, or -1 before the first play.

    // Maps each numbered search result to a song in the library.
    int searchResults[MAX_SONGS];

    // files.cpp loads the library first so it can look up saved song IDs.
    int findSong(int id) const;
    bool loadProfile(const std::string& user);
    bool loadSongs();
    void saveSongs() const;
    void loadPlaylists();
    void savePlaylists() const;

    // playlists.cpp handles the menu actions that change or display a playlist.
    Playlist* appendPlaylist(std::string name);
    void createPlaylist();
    void playlistAction(int choice);
    void display(const Playlist& playlist) const;
    void addSong(SongList& songs);
    void deleteSong(Playlist& playlist);
    void shuffleSongs(const SongList& songs);
    void managePlaylist(Playlist* playlist, Playlist* previous);

    // playback.cpp handles search, simulated playback and rankings.
    int search();
    void playSong();
    void showLastPlayed() const;
    void showHistory() const;
    void sortResults(int indexes[], int count, int order) const;
    void rankSongs(bool topFive);

public:
    ~Player();
    void run();
};
