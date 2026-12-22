#include "player.h"
#include <iostream>

using namespace std;

string ask(string prompt) {
    cout << prompt;
    string line;
    getline(cin, line);

    return line;
}

// A failed read returns -1, which is outside every menu's valid range.
int askNumber(string prompt) {
    cout << prompt;
    int value;
    if (!(cin >> value)) {
        if (cin.eof()) return -1;
        cin.clear();
        value = -1;
    }
    // Consume the rest of the line so the next getline can read a fresh answer.
    cin.ignore(10000, '\n');
    return value;
}

void showSong(const Song& song) {
    cout << song.title << " - " << song.artist << '\n';
}

void showMenu(string user) {
    cout << "\nMusic Player - " << user << '\n'
         << " 1  Create playlist          8  Search history\n"
         << " 2  Add song                 9  Last played song\n"
         << " 3  Delete song             10  Sort songs\n"
         << " 4  Display playlist        11  Play a song\n"
         << " 5  Count songs             12  Rename or delete playlist\n"
         << " 6  Shuffle playlist        13  Top five played\n"
         << " 7  Search songs\n"
         << " 0  Exit\n";
}

Player::~Player() {
    // Save the next playlist before deleting this one and its song nodes.
    while (firstPlaylist != nullptr) {
        Playlist* old = firstPlaylist;
        firstPlaylist = firstPlaylist->next;
        delete old;
    }
}

// The username becomes part of a filename, so keep path characters out.
bool validUsername(const string& name) {
    const string allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
    return !name.empty() && name.find_first_not_of(allowed) == string::npos;
}

void Player::run() {
    string user = ask("Username: ");
    while (!validUsername(user)) {
        if (!cin) return;
        cout << "Use letters, numbers or underscores only.\n";
        user = ask("Username: ");
    }

    if (!loadProfile(user)) return;

    while (cin) {
        showMenu(user);
        int choice = askNumber("Choice: ");

        switch (choice) {
            case 0: return;
            case 1: createPlaylist(); break;
            // These actions all start by asking which playlist to use.
            case 2: case 3: case 4: case 5: case 6: case 12:
                playlistAction(choice);
                break;
            case 7: search(); break;
            case 8: showHistory(); break;
            case 9: showLastPlayed(); break;
            case 10: rankSongs(false); break;
            case 11: playSong(); break;
            case 13: rankSongs(true); break;
            default: cout << "Invalid menu option.\n";
        }
    }
}

#ifndef PLAYER_GUI
int main() {
    Player player;
    player.run();
    return 0;
}
#endif
