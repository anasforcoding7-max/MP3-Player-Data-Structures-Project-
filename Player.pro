QT += widgets
CONFIG += c++17
DEFINES += PLAYER_GUI
TARGET = Player
SOURCES += gui/gui.cpp main.cpp files.cpp playlists.cpp playback.cpp song_list.cpp stack.cpp binary_tree.cpp
HEADERS += player.h song.h song_list.h stack.h binary_tree.h
