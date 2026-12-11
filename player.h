#pragma once

#include "data_structures.h"

extern Song songs[MAX_SONGS];
extern int songCount;
extern Playlist lists[MAX_LISTS];
extern int listCount;
extern Stack<std::string> searches;
extern Stack<int> played;
extern Song* results[MAX_SONGS];
extern int resultCount;

Song* findSong(int id);
void showSong(int id);
int readNumber();
void setDataFolder(const char* executablePath);
void loadSongs();
void loadLists();
void save();
void showLibrary();
int searchSongs();
void playSong();
void topFive();
void printList(int index);
void createList();
void addSong();
void deleteSong();
void traverse();
void managePlaylist();
