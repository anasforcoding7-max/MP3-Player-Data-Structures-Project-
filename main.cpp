#include "music_player.h"

int main(int argc, char* argv[]) {
    MusicPlayer player(argc > 0 ? argv[0] : "");
    player.run();
}