#include "player.h"
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

const int DEFAULT_COUNT = 12;
const Song DEFAULT_SONGS[DEFAULT_COUNT] = {
    {1, "Blinding Lights", "The Weeknd", 0, 0},
    {2, "Levitating", "Dua Lipa", 0, 0},
    {3, "As It Was", "Harry Styles", 0, 0},
    {4, "Bad Habits", "Ed Sheeran", 0, 0},
    {5, "Stay", "The Kid LAROI", 0, 0},
    {6, "Save Your Tears", "The Weeknd", 0, 0},
    {7, "Easy On Me", "Adele", 0, 0},
    {8, "Heat Waves", "Glass Animals", 0, 0},
    {9, "Peaches", "Justin Bieber", 0, 0},
    {10, "Drivers License", "Olivia Rodrigo", 0, 0},
    {11, "Flowers", "Miley Cyrus", 0, 0},
    {12, "Cruel Summer", "Taylor Swift", 0, 0}
};

int Player::findSong(int id) const {
    for (int i = 0; i < songCount; i++) {
        if (library[i].id == id) return i;
    }
    return -1;
}

bool parseSong(const string& line, Song& song) {
    istringstream row(line);
    string id;

    getline(row, id, '|');
    getline(row, song.title, '|');
    getline(row, song.artist, '|');

    try {
        song.id = stoi(id);
        song.plays = 0;
    } catch (const exception&) {
        return false;
    }
    song.lastPlay = 0;
    if (song.title.empty() || song.artist.empty()) return false;
    return song.id > 0;
}

bool Player::loadSongs() {
    // Both executables use the same library. A standalone copy can keep it beside the exe.
    ifstream file("source code/musics.txt");
    if (!file) file.open("musics.txt");
    string line;
    while (getline(file, line)) {
        Song song;
        if (!parseSong(line, song)) continue;
        if (findSong(song.id) != -1) continue;
        if (songCount == MAX_SONGS) {
            cout << "Library exceeds 100 songs. Files left unchanged.\n";
            return false;
        }
        library[songCount] = song;
        songCount++;
    }

    if (songCount > 0) return true;
    cout << "No valid musics.txt found. Using built-in songs.\n";
    for (int i = 0; i < DEFAULT_COUNT; i++) {
        library[i] = DEFAULT_SONGS[i];
    }
    songCount = DEFAULT_COUNT;
    return true;
}

bool Player::loadProfile(const string& user) {
    if (!loadSongs()) return false;
    string folder = "users/" + user + "/";
    error_code error;
    filesystem::create_directories(folder, error);
    if (error) {
        cout << "Could not create the profile folder.\n";
        return false;
    }
    playlistFile = folder + "playlist.txt";
    playsFile = folder + "plays.txt";

    // Read an older profile until the user first saves in the new folder.
    ifstream file(playsFile);
    if (!file) file.open(user + "_plays.txt");
    string line;
    while (getline(file, line)) {
        istringstream row(line);
        int id;
        long long plays;
        if (!(row >> id >> plays) || plays < 0) continue;
        int index = findSong(id);
        if (index != -1) library[index].plays = plays;
    }
    ifstream playlists(playlistFile);
    if (!playlists) playlists.open(user + "_playlist.txt");
    loadPlaylists(playlists);
    return true;
}

void Player::savePlayCounts() const {
    ofstream file(playsFile);
    if (!file) {
        cout << "Could not save " << playsFile << ".\n";
        return;
    }
    for (int i = 0; i < songCount; i++)
        file << library[i].id << ' ' << library[i].plays << '\n';
}

void Player::loadPlaylists(istream& file) {
    Playlist* current = nullptr;
    string line;

    // P starts a playlist. Each S below it belongs to that playlist.
    while (getline(file, line)) {
        if (line.substr(0, 2) == "P|") {
            string name = line.substr(2);
            current = nullptr;
            if (!name.empty()) current = appendPlaylist(name);
        } else if (line.substr(0, 2) == "S|" && current != nullptr) {
            istringstream row(line.substr(2));
            int id;
            if (!(row >> id)) continue;
            // The ID stays the same if the library file is reordered.
            int index = findSong(id);
            if (index != -1) current->songs.append(index);
        }
    }
}

void Player::savePlaylists() const {
    ofstream file(playlistFile);
    if (!file) {
        cout << "Could not save " << playlistFile << ".\n";
        return;
    }
    Playlist* playlist = firstPlaylist;
    while (playlist != nullptr) {
        file << "P|" << playlist->name << '\n';
        SongNode* node = playlist->songs.first();
        while (node != nullptr) {
            file << "S|" << library[node->songIndex].id << '\n';
            node = node->next;
        }
        playlist = playlist->next;
    }
}
