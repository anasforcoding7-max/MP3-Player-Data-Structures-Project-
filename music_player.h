#pragma once

#include "library.h"
#include "playlist_manager.h"
#include "playback.h"

// Runs the menu and connects the other parts.
class MusicPlayer {
private:
    Library library;
    PlaylistManager playlists;
    Playback playback;
    void showMenu() const;

public:
    explicit MusicPlayer(const char* executablePath);
    void run();
};
