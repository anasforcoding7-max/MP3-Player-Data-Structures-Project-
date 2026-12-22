// This replaces the native window in the Python build only.
// Build from the project folder with the command in gui.py.
#include "../player.h"
#include "../binary_tree.h"
#include <iostream>
using namespace std;

bool validUsername(const string& name);

class PlayerWindow {
    Player player;

    void printSongs(int indexes[], int count) {
        for (int i = 0; i < count; i++) {
            const Song& s = player.library[indexes[i]];
            cout << "song|" << s.id << "|" << s.title << "|" << s.artist << "|" << s.plays << "\n";
        }
    }

    void library(int order, string query) {
        int rows[MAX_SONGS], count = 0;
        query = lowercase(query);
        for (int i = 0; i < player.songCount; i++) {
            const Song& s = player.library[i];
            if (lowercase(s.title).find(query) == string::npos &&
                lowercase(s.artist).find(query) == string::npos) continue;
            if (order == 3 && !s.lastPlay) continue;
            if (order == 4 && !s.plays) continue;
            rows[count++] = i;
        }
        if (order == 4) {
            player.sortResults(rows, count, 1);
            if (count > 5) count = 5;
        } else if (order || !query.empty()) {
            player.sortResults(rows, count, order);
        }
        printSongs(rows, count);
    }

    void handle(string action, int number, int value, string text) {
        if (action == "library") library(value, text);
        if (action == "search") {
            player.history.push(text);
            Stack<string> copy = player.history;
            while (copy.pop(text)) cout << "query|" << text << "\n";
        }
        if (action == "create" && !text.empty()) {
            Playlist* list = player.appendPlaylist(text);
            if (value) {
                for (int i = 0; i < player.songCount; i++) list->songs.append(i);
            }
            player.savePlaylists();
        }
        if (action == "lists") {
            for (Playlist* p = player.firstPlaylist; p; p = p->next)
                cout << "list|" << p->name << "\n";
        }

        int index = player.findSong(value);
        if (action == "play" && index >= 0) {
            player.lastPlayed = index;
            player.library[index].plays++;
            player.library[index].lastPlay = ++player.playNumber;
            player.saveSongs();
        }

        // The playlist dropdown uses zero-based positions.
        Playlist* p = player.firstPlaylist;
        for (int i = 0; p && i < number; i++) p = p->next;
        if (!p || number < 0) return;
        if (action == "tracks") {
            int rows[MAX_SONGS], count = 0;
            BinaryTree<int> tree;
            for (SongNode* n = p->songs.first(); n; n = n->next) {
                rows[count++] = n->songIndex;
                tree.add(n->songIndex);
            }
            if (value) tree.traverse(value, rows);
            printSongs(rows, count);
        }
        if (action == "add" && index >= 0) {
            if (p->songs.append(index)) player.savePlaylists();
            else cout << "Already in this playlist.\n";
        }
        if (action == "remove") {
            // The displayed row may be shuffled, so look up its original position.
            int position = 1;
            for (SongNode* n = p->songs.first(); n; n = n->next) {
                if (n->songIndex == index) {
                    p->songs.remove(position);
                    player.savePlaylists();
                    break;
                }
                position++;
            }
        }
    }

public:
    void run() {
        string user, action, text;
        getline(cin, user);
        if (!validUsername(user) || !player.loadProfile(user)) return;

        // Each request is one line. A blank line ends the reply.
        int number, value;
        while (cin >> action >> number >> value) {
            cin.get();
            getline(cin, text);
            handle(action, number, value, text);
            cout << endl;
        }
    }
};

int main() {
    PlayerWindow window;
    window.run();
}
