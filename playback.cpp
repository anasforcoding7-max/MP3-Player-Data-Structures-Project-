#include "player.h"
#include <cctype>
#include <iostream>

using namespace std;

const int BY_TITLE = 0;
const int MOST_PLAYED = 1;
const int LEAST_PLAYED = 2;
const int MOST_RECENT = 3;

string lowercase(string text) {
    for (size_t i = 0; i < text.length(); i++) {
        text[i] = tolower((unsigned char)text[i]);
    }
    return text;
}

bool shouldSwap(const Song& left, const Song& right, int order) {
    switch (order) {
        case BY_TITLE: return lowercase(left.title) > lowercase(right.title);
        case MOST_PLAYED: return left.plays < right.plays;
        case LEAST_PLAYED: return left.plays > right.plays;
        case MOST_RECENT: return left.lastPlay < right.lastPlay;
        default: return false;
    }
}

// Bubble sort moves indexes so each playlist still points to the same songs.
void Player::sortResults(int indexes[], int count, int order) const {
    for (int end = count - 1; end > 0; end--) {
        for (int i = 0; i < end; i++) {
            const Song& left = library[indexes[i]];
            const Song& right = library[indexes[i + 1]];
            if (shouldSwap(left, right, order)) {
                int temp = indexes[i];
                indexes[i] = indexes[i + 1];
                indexes[i + 1] = temp;
            }
        }
    }
}

int Player::search() {
    string query = ask("Search by song or artist: ");
    if (query.empty()) {
        cout << "Search cannot be empty.\n";
        return 0;
    }
    // Keep the user's spelling in history, even if the search finds no matches.
    history.push(query);
    query = lowercase(query);

    int count = 0;
    for (int i = 0; i < songCount; i++) {
        string title = lowercase(library[i].title);
        string artist = lowercase(library[i].artist);
        if (title.find(query) != string::npos || artist.find(query) != string::npos) {
            searchResults[count] = i;
            count++;
        }
    }
    if (count == 0) {
        cout << "No songs found.\n";
        return 0;
    }

    sortResults(searchResults, count, BY_TITLE);
    for (int i = 0; i < count; i++) {
        const Song& song = library[searchResults[i]];
        cout << i + 1 << ". [ID " << song.id << "] ";
        showSong(song);
    }
    return count;
}

void Player::playSong() {
    int count = search();
    if (count == 0) return;

    int choice = askNumber("Result number to play: ");
    if (choice < 1 || choice > count) {
        cout << "Invalid choice.\n";
        return;
    }

    // Result 1 is at searchResults[0]. Its value tells us where to find the song.
    lastPlayed = searchResults[choice - 1];
    Song& song = library[lastPlayed];
    song.plays++;

    // Playing a song again replaces its previous place in the recent list.
    playNumber++;
    song.lastPlay = playNumber;
    cout << "Now playing: ";
    showSong(song);
    saveSongs();
}

void Player::showLastPlayed() const {
    if (lastPlayed == -1) {
        cout << "No songs have been played yet.\n";
        return;
    }
    cout << "Last played: ";
    showSong(library[lastPlayed]);
}

void Player::showHistory() const {
    if (history.empty()) cout << "Search history is empty.\n";

    // Pop a copy so viewing the history does not erase it.
    Stack<string> copy = history;
    string query;
    while (copy.pop(query)) {
        cout << query << '\n';
    }
}

void Player::rankSongs(bool topFive) {
    int order = MOST_PLAYED;
    if (!topFive) {
        order = askNumber("1 Most played  2 Least played  3 Recently played: ");
    }
    if (order < MOST_PLAYED || order > MOST_RECENT) {
        cout << "Invalid choice.\n";
        return;
    }

    // Recent songs come from this session. Top five uses the saved play counts.
    // The regular most/least played rankings also include songs with zero plays.
    int ranked[MAX_SONGS];
    int count = 0;
    for (int i = 0; i < songCount; i++) {
        if (order == MOST_RECENT && library[i].lastPlay == 0) continue;
        if (topFive && library[i].plays == 0) continue;
        ranked[count] = i;
        count++;
    }
    if (count == 0) {
        cout << "No songs have been played yet.\n";
        return;
    }

    sortResults(ranked, count, order);
    if (topFive) {
        cout << "Top played songs\n";
        if (count > 5) count = 5;
    }
    for (int i = 0; i < count; i++) {
        const Song& song = library[ranked[i]];
        if (song.plays == 1) cout << "1 play: ";
        else cout << song.plays << " plays: ";
        showSong(song);
    }
}
