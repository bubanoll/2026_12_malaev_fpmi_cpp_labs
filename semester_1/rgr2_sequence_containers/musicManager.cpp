#include "MusicManager.h"

MusicManager::MusicManager(std::size_t max_history_m, std::size_t save_step_k, std::string filename)
    : max_history_size_(max_history_m),
      save_step_(save_step_k),
      history_file_(std::move(filename)) {}

void MusicManager::SaveHistoryToFile() const {
    std::ofstream out(history_file_);
    if (!out.is_open()) {
        throw std::runtime_error("Не удалось открыть файл истории: " + history_file_);
    }

    for (const auto& track : history_) {
        out << track.id << " | " << track.title << " | ";
        for (std::size_t i = 0; i < track.singers.size(); ++i) {
            out << track.singers[i] << (i + 1 < track.singers.size() ? ", " : "");
        }
        out << " | " << track.duration << "s\n";
    }
}

void MusicManager::AddToHistory(const Track& track) {
    if (max_history_size_ == 0) {
        return;
    }

    if (history_.size() >= max_history_size_) {
        history_.pop_back();
    }

    history_.push_front(track);
    ++added_since_save_;

    if (save_step_ > 0 && added_since_save_ >= save_step_) {
        SaveHistoryToFile();
        added_since_save_ = 0;
    }
}

void MusicManager::LoadPlaylistFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw std::runtime_error("Не удалось открыть файл с треками: " + filename);
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string id_str, title, singers_str, duration_str;

        if (std::getline(ss, id_str, ';') &&
            std::getline(ss, title, ';') &&
            std::getline(ss, singers_str, ';') &&
            std::getline(ss, duration_str, ';')) {

            Track track;
            track.id = std::stoi(id_str);
            track.title = title;
            track.duration = std::stoi(duration_str);

            std::stringstream singers_ss(singers_str);
            std::string singer;
            while (std::getline(singers_ss, singer, ',')) {
                if (!singer.empty() && singer[0] == ' ') {
                    singer.erase(0, 1);
                }
                track.singers.push_back(singer);
            }

            AddToPlaylist(track);
        }
    }
}

void MusicManager::AddToPlaylist(const Track& track) {
    for (const auto& t : playlist_) {
        if (t.id == track.id) {
            throw std::invalid_argument("Трек с таким ID уже есть в плейлисте");
        }
    }
    playlist_.push_back(track);
    if (current_playlist_index_ == -1) {
        current_playlist_index_ = 0;
    }
}

void MusicManager::PlayTrackByIndex(std::size_t index) {
    if (index >= playlist_.size()) {
        throw std::out_of_range("Индекс трека выходит за границы плейлиста");
    }
    current_playlist_index_ = static_cast<int>(index);
    std::cout << "[Плейлист] Играет: " << playlist_[index].title << "\n";
    AddToHistory(playlist_[index]);
}

void MusicManager::SkipTracks(int offset) {
    if (playlist_.empty()) {
        throw std::runtime_error("Плейлист пуст");
    }
    int new_index = current_playlist_index_ + offset;
    if (new_index < 0 || new_index >= static_cast<int>(playlist_.size())) {
        throw std::out_of_range("Перемотка выходит за пределы плейлиста");
    }
    PlayTrackByIndex(static_cast<std::size_t>(new_index));
}

void MusicManager::SwapPlaylistTracks(std::size_t index1, std::size_t index2) {
    if (index1 >= playlist_.size() || index2 >= playlist_.size()) {
        throw std::out_of_range("Некорректные индексы для обмена треков");
    }
    std::swap(playlist_[index1], playlist_[index2]);
}

void MusicManager::PlayNext(const Track& track) {
    up_next_.push_front(track);
}

void MusicManager::AddToQueueEnd(const Track& track) {
    up_next_.push_back(track);
}

void MusicManager::PlayCurrentOrNext() {
    if (!up_next_.empty()) {
        Track current = up_next_.front();
        up_next_.pop_front();
        std::cout << "[Играть далее] Играет: " << current.title << "\n";
        AddToHistory(current);
        return;
    }

    if (!playlist_.empty() && current_playlist_index_ >= 0 &&
        current_playlist_index_ < static_cast<int>(playlist_.size())) {
        PlayTrackByIndex(static_cast<std::size_t>(current_playlist_index_));
        if (current_playlist_index_ + 1 < static_cast<int>(playlist_.size())) {
            ++current_playlist_index_;
        }
    } else {
        std::cout << "Нет доступных треков для воспроизведения.\n";
    }
}

void MusicManager::RemoveFromHistoryById(int track_id) {
    std::size_t old_size = history_.size();
    history_.remove_if([track_id](const Track& t) {
        return t.id == track_id;
    });

    if (history_.size() != old_size) {
        SaveHistoryToFile();
    }
}

void MusicManager::PrintStatus() const {
    std::cout << "\n--- Текущее состояние ---\n";
    std::cout << "Плейлист (" << playlist_.size() << "): ";
    for (const auto& t : playlist_) std::cout << "[" << t.id << ": " << t.title << "] ";
    
    std::cout << "\nИграть далее (" << up_next_.size() << "): ";
    for (const auto& t : up_next_) std::cout << "[" << t.id << ": " << t.title << "] ";

    std::cout << "\nИстория (" << history_.size() << "): ";
    for (const auto& t : history_) std::cout << "[" << t.id << ": " << t.title << "] ";
    std::cout << "\n-------------------------\n\n";
}
