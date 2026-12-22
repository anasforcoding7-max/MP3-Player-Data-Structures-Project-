#include "player.h"
#include "binary_tree.h"
#include <iostream>
#include <sstream>

using namespace std;

// Both loading and creating playlists add to the end to keep menu numbers in order.
Playlist* Player::appendPlaylist(string name) {
    Playlist* playlist = new Playlist;
    playlist->name = name;

    if (firstPlaylist == nullptr) {
        firstPlaylist = playlist;
    } else {
        Playlist* last = firstPlaylist;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = playlist;
    }
    return playlist;
}

void Player::display(const Playlist& playlist) const {
    cout << "\nPlaylist: " << playlist.name << '\n';
    if (playlist.songs.size() == 0) cout << "Playlist is empty.\n";

    SongNode* node = playlist.songs.first();
    int position = 1;
    while (node != nullptr) {
        cout << position << ". ";
        showSong(library[node->songIndex]);
        position++;
        node = node->next;
    }
}

void Player::createPlaylist() {
    string name = ask("Playlist name: ");
    if (name.empty()) {
        cout << "Name cannot be empty.\n";
        return;
    }

    string answer = ask("Type a to list and add all songs, or Enter for an empty playlist: ");
    if (!cin) return;
    if (answer != "a" && answer != "A" && !answer.empty()) {
        cout << "Invalid choice. Playlist not created.\n";
        return;
    }

    Playlist* playlist = appendPlaylist(name);
    if (!answer.empty()) {
        for (int i = 0; i < songCount; i++) {
            playlist->songs.append(i);
        }
        display(*playlist);
    }
    cout << "Playlist created. Total songs: " << playlist->songs.size() << '\n';
    savePlaylists();
}

void Player::addSong(SongList& songs) {
    for (int i = 0; i < songCount; i++) {
        cout << library[i].id << ". ";
        showSong(library[i]);
    }

    int id = askNumber("Song ID: ");
    int index = findSong(id);
    if (index == -1) {
        cout << "Song doesn't exist\n";
        return;
    }

    // With three songs, positions 1 to 3 insert before a song. Position 4 appends.
    // Pressing Enter keeps that last position.
    int lastPosition = songs.size() + 1;
    int position = lastPosition;
    string answer = ask("Position (1 to " + to_string(lastPosition) + ", Enter for end): ");
    if (!cin) return;
    if (!answer.empty()) {
        istringstream input(answer);
        input >> position;
    }

    if (position < 1 || position > lastPosition) {
        cout << "Invalid position.\n";
    } else if (songs.insert(index, position)) {
        cout << "Song successfully added\n";
        savePlaylists();
    } else {
        cout << "Song already in playlist.\n";
    }
}

void Player::deleteSong(Playlist& playlist) {
    display(playlist);
    if (playlist.songs.size() == 0) return;

    // Delete by the number just displayed. A song can have a different ID in the library.
    int position = askNumber("Song number to delete: ");
    if (playlist.songs.remove(position)) {
        cout << "Song deleted successfully\n";
        savePlaylists();
    } else {
        cout << "Song doesn't exist\n";
    }
}

void Player::managePlaylist(Playlist* playlist, Playlist* previous) {
    int action = askNumber("1 Rename  2 Delete: ");
    if (action == 1) {
        string name = ask("New name: ");
        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            return;
        }
        playlist->name = name;
        cout << "Playlist renamed.\n";
    } else if (action == 2) {
        // If we're deleting the first playlist, move the start of the chain forward.
        // Otherwise, tell the previous playlist to skip over this one.
        if (previous == nullptr) firstPlaylist = playlist->next;
        else previous->next = playlist->next;
        delete playlist;
        cout << "Playlist deleted.\n";
    } else {
        cout << "Invalid choice.\n";
        return;
    }
    savePlaylists();
}

void Player::shuffleSongs(const SongList& songs) {
    if (songs.size() == 0) {
        cout << "Playlist is empty.\n";
        return;
    }
    int order = askNumber("1 Preorder  2 Inorder  3 Postorder: ");
    if (order < 1 || order > 3) {
        cout << "Invalid choice.\n";
        return;
    }

    // Shuffle displays a tree traversal. The original playlist stays in its saved order.
    BinaryTree<int> tree;
    SongNode* node = songs.first();
    while (node != nullptr) {
        tree.add(node->songIndex);
        node = node->next;
    }

    int shuffled[MAX_SONGS];
    tree.traverse(order, shuffled);
    for (int i = 0; i < songs.size(); i++) {
        showSong(library[shuffled[i]]);
    }
}

void Player::playlistAction(int choice) {
    if (firstPlaylist == nullptr) {
        cout << "No playlists. Create one first.\n";
        return;
    }

    int count = 0;
    Playlist* current = firstPlaylist;
    while (current != nullptr) {
        count++;
        cout << count << ". " << current->name << '\n';
        current = current->next;
    }
    int selected = askNumber("Playlist number: ");
    if (selected < 1 || selected > count) {
        cout << "Invalid choice.\n";
        return;
    }

    // Keep the previous playlist in case the user chooses to delete this one.
    Playlist* previous = nullptr;
    current = firstPlaylist;
    for (int i = 1; i < selected; i++) {
        previous = current;
        current = current->next;
    }

    switch (choice) {
        case 2: addSong(current->songs); break;
        case 3: deleteSong(*current); break;
        case 4: display(*current); break;
        case 5: cout << "Total songs: " << current->songs.size() << '\n'; break;
        case 6: shuffleSongs(current->songs); break;
        case 12: managePlaylist(current, previous); break;
    }
}
