# MP3 Music Player — Design Report

## Overview

A basic C++ console music player. Enter a name, then choose an action from the menu.

## Data structures

- Fixed arrays store the song library and playlist names.
- A doubly linked list stores each playlist's song IDs.
- A stack template stores search history and recently played songs.
- A tree template provides pre-order, in-order, and post-order playlist traversal.

## Features

Create playlists; add, delete, display, and count songs; search by title or artist; play a result; view history and last played; sort by play count or recent plays; rename or delete playlists; and show the top five played songs.

## Files

`musics.txt` stores songs as `id|title|artist|plays`. `playlist.txt` stores playlist names and song IDs. The program reads and writes both files. Search and play histories last until the program closes.

## Build

```powershell
g++ -std=c++17 main.cpp -o mp3_player.exe
.\mp3_player.exe
```

Capture screenshots from the running program for submission.
