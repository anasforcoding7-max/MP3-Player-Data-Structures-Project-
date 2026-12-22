#pragma once

#include <string>

const int MAX_SONGS = 100;

struct Song {
    int id;
    std::string title;
    std::string artist;
    long long plays; // This profile's total across all sessions.
    int lastPlay;    // Most recent play number this session, or 0 if unplayed.
};
