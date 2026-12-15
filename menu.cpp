#include "music_player.h"
#include "input.h"

#include <iostream>
#include <string>

using namespace std;

static string dataFile(const char* executablePath, const string& name) {
    string path = executablePath ? executablePath : "";
    size_t slash = path.find_last_of("/\\");
    if (slash == string::npos) path.clear();
    else path.erase(slash + 1);
    return path + name;
}

MusicPlayer::MusicPlayer(const char* executablePath)
    : library(dataFile(executablePath, "musics.txt")),
      playlists(library, dataFile(executablePath, "playlist.txt")), playback(library) {}

void MusicPlayer::showMenu() const {
    cout << "\n1 Create playlist\n"
         << "2 Add song to playlist\n"
         << "3 Delete song from playlist\n"
         << "4 Display playlist\n"
         << "5 Count songs in playlist\n"
         << "6 Shuffle playlist\n"
         << "7 Search for songs\n"
         << "8 Search history\n"
         << "9 Last played song\n"
         << "10 Sort songs\n"
         << "11 Play a song\n"
         << "12 Rename or delete playlist\n"
         << "13 Top five played\n"
         << "0 Exit\n";
}

void MusicPlayer::run() {
    library.load();
    playlists.load();
    string username;
    if (!readLine("Username: ", username)) return;
    int choice = -1;
    while (choice != 0) {
        cout << "\nMusic Player - " << username << '\n';
        showMenu();
        choice = readNumber("Choice: ");
        switch (choice) {
            case 1: playlists.createPlaylist(); break;
            case 2: playlists.addSong(); break;
            case 3: playlists.deleteSong(); break;
            case 4: playlists.displayPlaylist(); break;
            case 5: playlists.countSongs(); break;
            case 6: playlists.traversePlaylist(); break;
            case 7: playback.search(); break;
            case 8: playback.showSearchHistory(); break;
            case 9: playback.showLastPlayed(); break;
            case 10: playback.sortSongs(); break;
            case 11: playback.playSong(); break;
            case 12: playlists.managePlaylist(); break;
            case 13: playback.showTopFive(); break;
            case 0: break;
            default: cout << "Invalid menu option.\n";
        }
    }
    library.save();
    playlists.save();
}