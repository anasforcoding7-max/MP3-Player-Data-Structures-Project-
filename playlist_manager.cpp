#include "playlist_manager.h"
#include "binary_tree.h"
#include "input.h"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

PlaylistManager::PlaylistManager(Library& songs, const string& path)
    : library(songs), playlistCount(0), fileName(path) {}

void PlaylistManager::load() {
    ifstream file(fileName);
    string line;
    int current = -1;
    while (getline(file, line)) {
        if (line.substr(0, 2) == "P|") {
            if (playlistCount == MAX_PLAYLISTS) { current = -1; continue; }
            current = playlistCount++;
            playlists[current].name = line.substr(2);
        } else if (current >= 0 && line.substr(0, 2) == "S|") {
            istringstream input(line.substr(2));
            int id;
            char extra;
            if ((input >> id) && !(input >> extra) && library.find(id))
                playlists[current].songs.add(id);
        }
    }
}

void PlaylistManager::save() const {
    ofstream file(fileName);
    if (!file) return;
    for (int i = 0; i < playlistCount; ++i) {
        file << "P|" << playlists[i].name << '\n';
        int id;
        for (int pos = 0; playlists[i].songs.get(pos, id); ++pos) file << "S|" << id << '\n';
    }
}

int PlaylistManager::choosePlaylist() {
    if (playlistCount == 0) { cout << "No playlists. Create one first.\n"; return -1; }
    for (int i = 0; i < playlistCount; ++i) cout << i + 1 << ". " << playlists[i].name << '\n';
    int choice = readNumber("Playlist number: ");
    if (choice < 1 || choice > playlistCount) { cout << "Invalid choice.\n"; return -1; }
    return choice - 1;
}

void PlaylistManager::printPlaylist(int index) const {
    cout << '\n' << playlists[index].name << '\n';
    if (playlists[index].songs.size() == 0) { cout << "Playlist is empty.\n"; return; }
    int id;
    for (int pos = 0; playlists[index].songs.get(pos, id); ++pos) {
        cout << pos + 1 << ". ";
        library.show(id);
    }
}

void PlaylistManager::createPlaylist() {
    if (playlistCount == MAX_PLAYLISTS) { cout << "Playlist limit reached.\n"; return; }
    string name;
    if (!readLine("Playlist name: ", name)) return;
    if (name.empty()) { cout << "Name cannot be empty.\n"; return; }
    int index = playlistCount++;
    playlists[index].name = name;
    string answer;
    while (readLine("Type a to add a song, or press Enter to finish: ", answer)) {
        if (answer != "a" && answer != "A") break;
        addSongToPlaylist(index);
    }
    save();
}

void PlaylistManager::addSongToPlaylist(int index) {
    library.showAll();
    int id = readNumber("Song ID: ");
    if (!library.find(id)) cout << "Song doesn't exist.\n";
    else if (!playlists[index].songs.add(id)) cout << "Song already in playlist or playlist is full.\n";
    else { cout << "Song successfully added\n"; save(); }
}

void PlaylistManager::addSong() {
    int index = choosePlaylist();
    if (index >= 0) addSongToPlaylist(index);
}

void PlaylistManager::deleteSong() {
    int index = choosePlaylist();
    if (index < 0) return;
    if (playlists[index].songs.size() == 0) { cout << "Playlist is empty.\n"; return; }
    printPlaylist(index);
    int position = readNumber("Song number to delete: ");
    if (!playlists[index].songs.remove(position - 1)) { cout << "Song doesn't exist\n"; return; }
    cout << "Song deleted successfully\n";
    save();
}

void PlaylistManager::displayPlaylist() {
    int index = choosePlaylist();
    if (index >= 0) printPlaylist(index);
}

void PlaylistManager::countSongs() {
    int index = choosePlaylist();
    if (index >= 0) cout << "Total songs: " << playlists[index].songs.size() << '\n';
}

void PlaylistManager::traversePlaylist() {
    int index = choosePlaylist();
    if (index < 0) return;
    if (playlists[index].songs.size() == 0) { cout << "Playlist is empty.\n"; return; }
    int order = readNumber("1 Preorder  2 Inorder  3 Postorder: ");
    if (order < 1 || order > 3) { cout << "Invalid choice.\n"; return; }
    BinaryTree<int> tree;
    int id;
    for (int pos = 0; playlists[index].songs.get(pos, id); ++pos) tree.add(id);
    int result[MAX_SONGS];
    int count = tree.getOrder(order, result);
    for (int i = 0; i < count; ++i) library.show(result[i]);
}

void PlaylistManager::managePlaylist() {
    int index = choosePlaylist();
    if (index < 0) return;
    int choice = readNumber("1 Rename  2 Delete: ");
    if (choice == 1) {
        string name;
        if (!readLine("New name: ", name)) return;
        if (name.empty()) { cout << "Name cannot be empty.\n"; return; }
        playlists[index].name = name;
    } else if (choice == 2) {
        for (int i = index; i < playlistCount - 1; ++i) {
            playlists[i].name = playlists[i + 1].name;
            playlists[i].songs.moveFrom(playlists[i + 1].songs);
        }
        --playlistCount;
        playlists[playlistCount].name.clear();
        playlists[playlistCount].songs.clear();
        cout << "Playlist deleted.\n";
    } else { cout << "Invalid choice.\n"; return; }
    save();
    if (choice == 1) cout << "Playlist renamed.\n";
}