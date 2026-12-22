#include "player.h"
#include <exception>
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
    string id, plays;

    getline(row, id, '|');
    getline(row, song.title, '|');
    getline(row, song.artist, '|');
    getline(row, plays);

    try {
        song.id = stoi(id);
        song.plays = stoll(plays);
    } catch (const exception&) {
        return false;
    }
    song.lastPlay = 0;
    if (song.title.empty() || song.artist.empty()) return false;
    return song.id > 0 && song.plays >= 0;
}

bool Player::loadSongs() {
    ifstream file("musics.txt");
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
    if (lowercase(user) == "default") {
        playlistFile = "playlist.txt";
    } else {
        playlistFile = user + "_playlist.txt";
        playsFile = user + "_plays.txt";
        for (int i = 0; i < songCount; i++) library[i].plays = 0;

        ifstream file(playsFile);
        string line;
        while (getline(file, line)) {
            istringstream row(line);
            int id;
            long long plays;
            if (!(row >> id >> plays) || plays < 0) continue;
            int index = findSong(id);
            if (index != -1) library[index].plays = plays;
        }
    }
    loadPlaylists();
    return true;
}

void Player::saveSongs() const {
    if (!playsFile.empty()) {
        ofstream file(playsFile);
        if (!file) {
            cout << "Could not save " << playsFile << ".\n";
            return;
        }
        for (int i = 0; i < songCount; i++)
            file << library[i].id << ' ' << library[i].plays << '\n';
        return;
    }

    ofstream file("musics.txt");
    if (!file) {
        cout << "Could not save musics.txt.\n";
        return;
    }
    for (int i = 0; i < songCount; i++) {
        const Song& song = library[i];
        file << song.id << '|' << song.title << '|' << song.artist << '|' << song.plays << '\n';
    }
}

void Player::loadPlaylists() {
    ifstream file(playlistFile);
    Playlist* current = nullptr;
    string line;

    while (getline(file, line)) {
        if (line.substr(0, 2) == "P|") {
            string name = line.substr(2);
            current = nullptr;
            if (!name.empty()) current = appendPlaylist(name);
        } else if (line.substr(0, 2) == "S|" && current != nullptr) {
            istringstream row(line.substr(2));
            int id;
            if (!(row >> id)) continue;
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
