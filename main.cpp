#include "player.h"

#include <iostream>
#include <string>

using namespace std;

static void menu() {
    cout << "\n1 Create playlist\n2 Add song\n3 Delete song\n4 Display playlist\n5 Count songs\n6 Shuffle (tree traversal)\n7 Search\n8 Search history\n9 Last played\n10 Sort\n11 Play song\n12 Rename/delete playlist\n13 Top five played\n0 Exit\nChoice: ";
}

int main(int argc, char* argv[]) {
    setDataFolder(argc > 0 ? argv[0] : ".");
    loadSongs();
    loadLists();
    cout << "Username: ";
    string user;
    getline(cin, user);
    int choice = -1;
    while (choice != 0) {
        cout << "\nMusic Player - " << user << '\n';
        menu();
        choice = readNumber();
        if (choice == 1) createList();
        else if (choice == 2) addSong();
        else if (choice == 3) deleteSong();
        else if (choice == 4) { int index = -1; if (listCount) { for (int i = 0; i < listCount; ++i) cout << i + 1 << ". " << lists[i].name << '\n'; cout << "Playlist number: "; index = readNumber() - 1; if (index < 0 || index >= listCount) { cout << "Invalid choice.\n"; index = -1; } } else cout << "No playlists. Create one first.\n"; if (index >= 0) printList(index); }
        else if (choice == 5) {
            int index = -1;
            if (!listCount) cout << "No playlists. Create one first.\n";
            else { for (int i = 0; i < listCount; ++i) cout << i + 1 << ". " << lists[i].name << '\n'; cout << "Playlist number: "; index = readNumber() - 1; if (index < 0 || index >= listCount) { cout << "Invalid choice.\n"; index = -1; } }
            if (index >= 0) { int count = 0; while (lists[index].songs.get(count) != -1) ++count; cout << "Total songs: " << count << '\n'; }
        }
        else if (choice == 6) traverse();
        else if (choice == 7) searchSongs();
        else if (choice == 8) { if (!searches.size()) cout << "Search history is empty.\n"; for (int i = 0; i < searches.size(); ++i) cout << searches.recent(i) << '\n'; }
        else if (choice == 9) { if (!played.size()) cout << "No songs played yet.\n"; else { cout << "Last played: "; showSong(played.recent(0)); } }
        else if (choice == 10) {
            cout << "1 Most played  2 Least played  3 Recently played: ";
            int sort = readNumber();
            if (sort == 3) { if (!played.size()) cout << "No songs played yet.\n"; for (int i = 0; i < played.size(); ++i) showSong(played.recent(i)); }
            else if (sort == 1 || sort == 2) {
                Song ordered[MAX_SONGS];
                for (int i = 0; i < songCount; ++i) ordered[i] = songs[i];
                for (int i = 0; i < songCount; ++i) for (int j = i + 1; j < songCount; ++j)
                    if ((sort == 1 && ordered[i].plays < ordered[j].plays) || (sort == 2 && ordered[i].plays > ordered[j].plays)) { Song temp = ordered[i]; ordered[i] = ordered[j]; ordered[j] = temp; }
                for (int i = 0; i < songCount; ++i) cout << ordered[i].plays << " plays: " << ordered[i].title << '\n';
            } else cout << "Invalid choice.\n";
        }
        else if (choice == 11) playSong();
        else if (choice == 12) managePlaylist();
        else if (choice == 13) topFive();
        else if (choice != 0) cout << "Invalid menu option.\n";
    }
    save();
}
