#pragma once

#include "song_list.h"
#include <string>

struct Playlist {
    std::string name;
    SongList songs;
};
