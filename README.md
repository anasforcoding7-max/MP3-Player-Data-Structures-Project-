# MP3 Music Player

A basic C++ console project. Build and run with:

```powershell
g++ -std=c++17 main.cpp player.cpp playlists.cpp data_structures.cpp -o mp3_player.exe
.\mp3_player.exe
```

The program reads and writes `musics.txt` and `playlist.txt` beside the executable, even when launched from a different working folder.

Playlists store song IDs in a doubly linked list and reject duplicate songs. For traversal, a binary tree is filled level by level in playlist order, then shown in pre-order, in-order, or post-order. The project also uses a stack template for search and play history, and fixed arrays for songs and playlists.
