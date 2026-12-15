#pragma once

#include <string>
#include <vector>
#include <deque>
#include <list>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <stdexcept>

struct Track {
    int id;
    std::string title;
    std::vector<std::string> singers;
    int duration;

    bool operator==(const Track& other) const {
        return id == other.id;
    }
};

class MusicManager {
private:
    std::vector<Track> playlist_;
    std::deque<Track> up_next_;
    std::list<Track> history_;

    int current_playlist_index_ = -1;
    std::size_t max_history_size_;
    std::size_t save_step_;
    std::size_t added_since_save_ = 0;
    std::string history_file_ = "history.txt";

    void SaveHistoryToFile() const;
    void AddToHistory(const Track& track);

public:
    MusicManager(std::size_t max_history_m, std::size_t save_step_k, std::string filename = "history.txt");

    void LoadPlaylistFromFile(const std::string& filename);
    void AddToPlaylist(const Track& track);
    void PlayTrackByIndex(std::size_t index);
    void SkipTracks(int offset);
    void SwapPlaylistTracks(std::size_t index1, std::size_t index2);

    void PlayNext(const Track& track);
    void AddToQueueEnd(const Track& track);

    void PlayCurrentOrNext();

    void RemoveFromHistoryById(int track_id);

    void PrintStatus() const;
};
