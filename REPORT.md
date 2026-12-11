# MP3 Music Player — Design Report

## Overview

A basic C++ console music player. Enter a name, then choose an action from the menu.

## Data structures

- Fixed arrays store the song library and playlist names.
- A doubly linked list stores each playlist's song IDs and prevents duplicate entries.
- A stack template stores search history and recently played songs.
- A binary tree is filled level by level in playlist order. Pre-order, in-order, and post-order show different sequences.

## Features

Create playlists; add, delete, display, and count songs; traverse a playlist; search by title or artist; play a result; view history and last played; sort by play count or recent plays; rename or delete playlists; and show the top five played songs.

## Files

`musics.txt` stores songs as `id|title|artist|plays`. `playlist.txt` stores playlist names and song IDs. Both files are read and written beside the executable. Search and play histories last until the program closes.

## Build

```powershell
g++ -std=c++17 main.cpp player.cpp playlists.cpp data_structures.cpp -o mp3_player.exe
.\mp3_player.exe
```

Capture screenshots from the running program for submission.
