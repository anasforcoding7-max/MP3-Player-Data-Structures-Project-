#include "player.h"

#include <iostream>

using namespace std;

static int chooseList() {
    if (!listCount) { cout << "No playlists. Create one first.\n"; return -1; }
    for (int i = 0; i < listCount; ++i) cout << i + 1 << ". " << lists[i].name << '\n';
    cout << "Playlist number: ";
    int number = readNumber();
    if (number < 1 || number > listCount) { cout << "Invalid choice.\n"; return -1; }
    return number - 1;
}

void printList(int index) {
    cout << lists[index].name << '\n';
    for (int j = 0, id; (id = lists[index].songs.get(j)) != -1; ++j) { cout << j + 1 << ". "; showSong(id); }
    if (lists[index].songs.get(0) == -1) cout << "Playlist is empty.\n";
}

void createList() {
    if (listCount == MAX_LISTS) { cout << "Playlist limit reached.\n"; return; }
    cout << "Playlist name: ";
    getline(cin, lists[listCount].name);
    if (lists[listCount].name.empty()) { cout << "Name cannot be empty.\n"; return; }
    int index = listCount++;
    while (true) {
        cout << "Type a to show songs and add one, or press Enter to finish: ";
        string answer;
        getline(cin, answer);
        if (answer != "a" && answer != "A") break;
        showLibrary();
        cout << "Song ID: ";
        int id = readNumber();
        if (!findSong(id)) cout << "Song doesn't exist.\n";
        else if (lists[index].songs.contains(id)) cout << "Song is already in this playlist.\n";
        else { lists[index].songs.add(id); cout << "Song successfully added\n"; }
    }
    save();
}

void addSong() {
    int index = chooseList();
    if (index < 0) return;
    showLibrary();
    cout << "Song ID: ";
    int id = readNumber();
    if (!findSong(id)) { cout << "Song doesn't exist.\n"; return; }
    if (lists[index].songs.contains(id)) { cout << "Song is already in this playlist.\n"; return; }
    lists[index].songs.add(id);
    save();
    cout << "Song successfully added\n";
}

void deleteSong() {
    int index = chooseList();
    if (index < 0) return;
    printList(index);
    if (lists[index].songs.get(0) == -1) return;
    cout << "Song number to delete: ";
    int number = readNumber();
    if (lists[index].songs.remove(number - 1)) { save(); cout << "Song deleted successfully\n"; }
    else cout << "Song doesn't exist\n";
}

void traverse() {
    int index = chooseList();
    if (index < 0) return;
    if (lists[index].songs.get(0) == -1) { cout << "Playlist is empty.\n"; return; }
    Tree<int> tree;
    for (int j = 0, id; (id = lists[index].songs.get(j)) != -1; ++j) tree.add(id);
    cout << "1 Preorder  2 Inorder  3 Postorder: ";
    int order = readNumber();
    if (order < 1 || order > 3) cout << "Invalid choice.\n";
    else tree.display(order);
}

void managePlaylist() {
    int index = chooseList();
    if (index < 0) return;
    cout << "1 Rename  2 Delete: ";
    int choice = readNumber();
    if (choice == 1) {
        cout << "New name: ";
        getline(cin, lists[index].name);
        if (!lists[index].name.empty()) save();
    } else if (choice == 2) {
        for (int j = index; j < listCount - 1; ++j) {
            lists[j].name = lists[j + 1].name;
            lists[j].songs.moveFrom(lists[j + 1].songs);
        }
        lists[listCount - 1].name.clear();
        --listCount;
        save();
        cout << "Playlist deleted.\n";
    } else cout << "Invalid choice.\n";
}
