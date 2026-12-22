#pragma once

#include <string>

const int MAX_SONGS = 100;

struct Song {
    int id;
    std::string title;
    std::string artist;
    long long plays;
    int lastPlay;
};
