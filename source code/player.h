#pragma once

#include "song.h"
#include "song_list.h"
#include "stack.h"
#include <iosfwd>
#include <string>

struct Playlist {
    std::string name;
    SongList songs;
    Playlist* next = nullptr;
};

bool validUsername(const std::string& name);
std::string ask(std::string prompt);
std::string lowercase(std::string text);
int askNumber(std::string prompt);
void showSong(const Song& song);

class Player {
    friend class PlayerWindow;
private:
    std::string playlistFile;
    std::string playsFile;
    Song library[MAX_SONGS];
    int songCount = 0;
    Playlist* firstPlaylist = nullptr;
    Stack<std::string> history;
    int playNumber = 0;
    int lastPlayed = -1;

    int searchResults[MAX_SONGS];

    int findSong(int id) const;
    bool loadProfile(const std::string& user);
    bool loadSongs();
    void savePlayCounts() const;
    void loadPlaylists(std::istream& file);
    void savePlaylists() const;

    Playlist* appendPlaylist(std::string name);
    void createPlaylist();
    void playlistAction(int choice);
    void display(const Playlist& playlist) const;
    void addSong(SongList& songs);
    void deleteSong(Playlist& playlist);
    void shuffleSongs(const SongList& songs);
    void managePlaylist(Playlist* playlist, Playlist* previous);

    int search();
    void playSong();
    void recordPlay(int index);
    void showLastPlayed() const;
    void showHistory() const;
    void sortResults(int indexes[], int count, int order) const;
    void rankSongs(bool topFive);

public:
    ~Player();
    void run();
};
