#include "player.h"

#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

static filesystem::path dataFolder;

void setDataFolder(const char* executablePath) {
    dataFolder = filesystem::absolute(executablePath).parent_path();
}

static string dataFile(const char* name) {
    return (dataFolder / name).string();
}

Song songs[MAX_SONGS];
int songCount = 0;
Playlist lists[MAX_LISTS];
int listCount = 0;
Stack<string> searches;
Stack<int> played;
Song *results[MAX_SONGS];
int resultCount = 0;

Song* findSong(int id) {
    for (int i = 0; i < songCount; ++i) if (songs[i].id == id) return &songs[i];
    return nullptr;
}

void showSong(int id) {
    Song *song = findSong(id);
    if (song) cout << song->title << " - " << song->artist << '\n';
}

int readNumber() {
    int number;
    if (cin >> number) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return number; }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return -1;
}

void loadSongs() {
    ifstream in(dataFile("musics.txt"));
    string line;
    while (getline(in, line) && songCount < MAX_SONGS) {
        size_t a = line.find('|'), b = line.find('|', a + 1), c = line.find('|', b + 1);
        if (a == string::npos || b == string::npos || c == string::npos) continue;
        string id = line.substr(0, a);
        if (id.size() >= 3 && (unsigned char)id[0] == 239) id.erase(0, 3);
        try { songs[songCount++] = {stoi(id), stoi(line.substr(c + 1)), line.substr(a + 1, b - a - 1), line.substr(b + 1, c - b - 1)}; }
        catch (...) {}
    }
    if (songCount == 0) {
        Song sample[] = {{1,0,"Blinding Lights","The Weeknd"},{2,0,"Levitating","Dua Lipa"},{3,0,"As It Was","Harry Styles"},
        {4,0,"Bad Habits","Ed Sheeran"},{5,0,"Stay","The Kid LAROI"},{6,0,"Save Your Tears","The Weeknd"},
        {7,0,"Easy On Me","Adele"},{8,0,"Heat Waves","Glass Animals"},{9,0,"Peaches","Justin Bieber"},{10,0,"Drivers License","Olivia Rodrigo"}};
        songCount = 10;
        for (int i = 0; i < songCount; ++i) songs[i] = sample[i];
    }
}

void loadLists() {
    ifstream in(dataFile("playlist.txt"));
    string line;
    int current = -1;
    while (getline(in, line) && listCount < MAX_LISTS) {
        if (line.substr(0, 2) == "P|") { current = listCount++; lists[current].name = line.substr(2); }
        else if (current >= 0 && line.substr(0, 2) == "S|") {
            try { int id = stoi(line.substr(2)); if (findSong(id) && !lists[current].songs.contains(id)) lists[current].songs.add(id); }
            catch (...) {}
        }
    }
}

void save() {
    ofstream out(dataFile("musics.txt"));
    for (int i = 0; i < songCount; ++i) out << songs[i].id << '|' << songs[i].title << '|' << songs[i].artist << '|' << songs[i].plays << '\n';
    ofstream file(dataFile("playlist.txt"));
    for (int i = 0; i < listCount; ++i) {
        file << "P|" << lists[i].name << '\n';
        for (int j = 0, id; (id = lists[i].songs.get(j)) != -1; ++j) file << "S|" << id << '\n';
    }
}

void showLibrary() {
    for (int i = 0; i < songCount; ++i) cout << songs[i].id << ". " << songs[i].title << " - " << songs[i].artist << '\n';
}

int searchSongs() {
    cout << "Search title or artist: ";
    string query;
    getline(cin, query);
    if (query.empty()) { cout << "Search cannot be empty.\n"; return 0; }
    searches.push(query);
    resultCount = 0;
    for (int i = 0; i < songCount; ++i) {
        string title = songs[i].title, artist = songs[i].artist, loweredQuery = query;
        for (char& c : title) c = (char)tolower((unsigned char)c);
        for (char& c : artist) c = (char)tolower((unsigned char)c);
        for (char& c : loweredQuery) c = (char)tolower((unsigned char)c);
        if (title.find(loweredQuery) != string::npos || artist.find(loweredQuery) != string::npos) results[resultCount++] = &songs[i];
    }
    for (int i = 0; i < resultCount; ++i) for (int j = i + 1; j < resultCount; ++j)
        if (results[i]->title > results[j]->title) { Song *temp = results[i]; results[i] = results[j]; results[j] = temp; }
    for (int i = 0; i < resultCount; ++i) cout << i + 1 << ". " << results[i]->title << " - " << results[i]->artist << " [" << results[i]->id << "]\n";
    if (!resultCount) cout << "No songs found.\n";
    return resultCount;
}

void playSong() {
    int count = searchSongs();
    if (!count) return;
    cout << "Enter result number to play: ";
    int number = readNumber();
    if (number < 1 || number > count) { cout << "Invalid choice.\n"; return; }
    Song *song = results[number - 1];
    ++song->plays;
    played.push(song->id);
    save();
    cout << "Now playing: " << song->title << " - " << song->artist << '\n';
}

void topFive() {
    Song sorted[MAX_SONGS];
    for (int i = 0; i < songCount; ++i) sorted[i] = songs[i];
    for (int i = 0; i < songCount; ++i) for (int j = i + 1; j < songCount; ++j)
        if (sorted[i].plays < sorted[j].plays) { Song temp = sorted[i]; sorted[i] = sorted[j]; sorted[j] = temp; }
    cout << "Top played songs:\n";
    for (int i = 0; i < songCount && i < 5; ++i) cout << i + 1 << ". " << sorted[i].title << " - " << sorted[i].artist << " (" << sorted[i].plays << ")\n";
}
