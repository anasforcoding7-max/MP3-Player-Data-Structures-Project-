#include "playback.h"
#include "input.h"

#include <algorithm>
#include <cctype>
#include <iostream>

using namespace std;

Playback::Playback(Library& songs) : library(songs) {}

string Playback::lowerCase(string text) const {
    for (char& letter : text) letter = tolower(letter);
    return text;
}

int Playback::searchSongs(Song* results[]) {
    string query;
    if (!readLine("Search by song or artist: ", query)) return 0;
    if (query.empty()) { cout << "Search cannot be empty.\n"; return 0; }
    searchHistory.push(query);
    string wanted = lowerCase(query);
    int count = 0;
    for (int i = 0; i < library.size(); ++i) {
        Song& song = library.songAt(i);
        string title = lowerCase(song.title), artist = lowerCase(song.artist);
        if (title.find(wanted) < title.length() || artist.find(wanted) < artist.length())
            results[count++] = &song;
    }
    for (int i = 0; i < count; ++i)
        for (int j = i + 1; j < count; ++j)
            if (lowerCase(results[i]->title) > lowerCase(results[j]->title)) swap(results[i], results[j]);
    for (int i = 0; i < count; ++i)
        cout << i + 1 << ". " << results[i]->title << " - "
             << results[i]->artist << " [ID " << results[i]->id << "]\n";
    if (count == 0) cout << "No songs found.\n";
    return count;
}

void Playback::search() {
    Song* results[MAX_SONGS];
    searchSongs(results);
}

void Playback::playSong() {
    Song* results[MAX_SONGS];
    int count = searchSongs(results);
    if (count == 0) return;
    int choice = readNumber("Result number to play: ");
    if (choice < 1 || choice > count) { cout << "Invalid choice.\n"; return; }
    Song* song = results[choice - 1];
    ++song->plays;
    recentlyPlayed.push(song->id);
    library.save();
    cout << "Now playing: " << song->title << " - " << song->artist << '\n';
}

void Playback::showSearchHistory() const {
    string query;
    if (!searchHistory.getRecent(0, query)) { cout << "Search history is empty.\n"; return; }
    for (int i = 0; searchHistory.getRecent(i, query); ++i) cout << query << '\n';
}

void Playback::showLastPlayed() const {
    int id;
    if (!recentlyPlayed.getRecent(0, id)) { cout << "No songs have been played yet.\n"; return; }
    cout << "Last played: ";
    library.show(id);
}

void Playback::sortByPlayCount(Song ordered[], bool mostFirst) const {
    for (int i = 0; i < library.size(); ++i) ordered[i] = library.songAt(i);
    for (int i = 0; i < library.size(); ++i)
        for (int j = i + 1; j < library.size(); ++j)
            if (mostFirst ? ordered[i].plays < ordered[j].plays : ordered[i].plays > ordered[j].plays)
                swap(ordered[i], ordered[j]);
}

void Playback::sortSongs() {
    int choice = readNumber("1 Most played  2 Least played  3 Recently played: ");
    if (choice == 3) {
        int id;
        if (!recentlyPlayed.getRecent(0, id)) { cout << "No songs have been played yet.\n"; return; }
        for (int i = 0; recentlyPlayed.getRecent(i, id); ++i) library.show(id);
        return;
    }
    if (choice != 1 && choice != 2) { cout << "Invalid choice.\n"; return; }
    Song ordered[MAX_SONGS];
    sortByPlayCount(ordered, choice == 1);
    for (int i = 0; i < library.size(); ++i)
        cout << ordered[i].plays << " plays: " << ordered[i].title << " - " << ordered[i].artist << '\n';
}

void Playback::showTopFive() const {
    Song ordered[MAX_SONGS];
    sortByPlayCount(ordered, true);
    int played = 0;
    while (played < library.size() && ordered[played].plays > 0) ++played;
    if (played == 0) { cout << "No songs played.\n"; return; }
    cout << "Top played songs\n";
    for (int i = 0; i < played && i < 5; ++i)
        cout << i + 1 << ". " << ordered[i].title << " - " << ordered[i].artist
             << " (" << ordered[i].plays << " plays)\n";
}