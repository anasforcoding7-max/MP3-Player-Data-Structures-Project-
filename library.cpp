#include "library.h"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

Library::Library(const string& path) : songCount(0), fileName(path) {}

bool Library::parseNumber(const string& text, int& number) const {
    istringstream input(text);
    char extra;
    return (input >> number) && !(input >> extra);
}

void Library::load() {
    songCount = 0;
    ifstream file(fileName);
    string line;
    while (getline(file, line) && songCount < MAX_SONGS) {
        istringstream row(line);
        string idText, title, artist, playsText;
        if (!getline(row, idText, '|') || !getline(row, title, '|') ||
            !getline(row, artist, '|') || !getline(row, playsText)) continue;
        if (idText.size() >= 3 && static_cast<unsigned char>(idText[0]) == 239) idText.erase(0, 3);
        Song song;
        if (!parseNumber(idText, song.id) || !parseNumber(playsText, song.plays) || find(song.id)) continue;
        song.title = title;
        song.artist = artist;
        if (song.plays < 0) song.plays = 0;
        songs[songCount++] = song;
    }
    if (songCount == 0) {
        Song examples[] = {
            {1, 0, "Blinding Lights", "The Weeknd"},
            {2, 0, "Levitating", "Dua Lipa"},
            {3, 0, "As It Was", "Harry Styles"},
            {4, 0, "Bad Habits", "Ed Sheeran"},
            {5, 0, "Stay", "The Kid LAROI"},
            {6, 0, "Save Your Tears", "The Weeknd"},
            {7, 0, "Easy On Me", "Adele"},
            {8, 0, "Heat Waves", "Glass Animals"},
            {9, 0, "Peaches", "Justin Bieber"},
            {10, 0, "Drivers License", "Olivia Rodrigo"}
        };
        songCount = 10;
        for (int i = 0; i < songCount; ++i) songs[i] = examples[i];
    }
}

void Library::save() const {
    ofstream file(fileName);
    if (!file) return;
    for (int i = 0; i < songCount; ++i)
        file << songs[i].id << '|' << songs[i].title << '|'
             << songs[i].artist << '|' << songs[i].plays << '\n';
}

int Library::size() const { return songCount; }
Song& Library::songAt(int index) { return songs[index]; }

const Song* Library::find(int id) const {
    for (int i = 0; i < songCount; ++i) if (songs[i].id == id) return &songs[i];
    return nullptr;
}

void Library::show(int id) const {
    const Song* song = find(id);
    if (song) cout << song->title << " - " << song->artist << '\n';
}

void Library::showAll() const {
    cout << "\nAvailable songs\n";
    for (int i = 0; i < songCount; ++i)
        cout << songs[i].id << ". " << songs[i].title << " - " << songs[i].artist << '\n';
}