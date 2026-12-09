# MP3 Music Player

A basic C++ console project. Build and run from this folder:

```powershell
g++ -std=c++17 main.cpp player.cpp playlists.cpp data_structures.cpp -o mp3_player.exe
.\mp3_player.exe
```

It uses fixed arrays for songs and playlists, a doubly linked list for playlist songs, a stack template for search and play history, and a tree template for playlist traversal. The menu includes playlist create/add/delete/display/count, search, play, history, sorting, playlist rename/delete, and top five played.

`musics.txt` stores songs as `id|title|artist|plays`. `playlist.txt` stores playlists. The program reads and writes both files.
