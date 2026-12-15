#include "MusicManager.h"
#include <locale>

int main() {
    std::setlocale(LC_ALL, ".UTF8");

    MusicManager player(3, 2, "history.txt");

    player.LoadPlaylistFromFile("tracks.txt");

    player.PlayTrackByIndex(1);
    player.SkipTracks(1);

    player.SwapPlaylistTracks(0, 2);

    Track t4{104, "Smells Like Teen Spirit", {"Nirvana"}, 301};
    Track t5{105, "Blinding Lights", {"The Weeknd"}, 200};

    player.AddToQueueEnd(t4);
    player.PlayNext(t5);

    player.PrintStatus();

    player.PlayCurrentOrNext();
    player.PlayCurrentOrNext();

    player.PrintStatus();

    player.RemoveFromHistoryById(103);
    player.PrintStatus();

    return 0;
}
