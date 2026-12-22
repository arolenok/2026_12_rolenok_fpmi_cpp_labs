#include "music_manager.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

MusicManager::MusicManager(int history_limit, int save_interval)
    : limit_(history_limit), interval_(save_interval) {
    if (limit_ < 0 || interval_ <= 0) {
        throw std::invalid_argument("Invalid history settings");
    }
}

void MusicManager::Add(const std::string& title, const std::string& singers, int duration) {
    int id = static_cast<int>(playlist_.size()) + 1;
    playlist_.push_back({id, title, singers, duration});
}

bool MusicManager::Valid(int number) const {
    return number >= 1 && number <= static_cast<int>(playlist_.size());
}

void MusicManager::Play(int number) {
    if (Valid(number)) {
        current_ = number;
        Listen(playlist_[number - 1]);
    }
}

void MusicManager::Skip(int steps) {
    if (steps <= static_cast<int>(playlist_.size()) - current_) {
        Play(current_ + steps);
    }
}

void MusicManager::Swap(int first, int second) {
    if (!Valid(first) || !Valid(second)) {
        return;
    }
    std::swap(playlist_[first - 1], playlist_[second - 1]);
    if (current_ == first) {
        current_ = second;
    } else if (current_ == second) {
        current_ = first;
    }
}

void MusicManager::QueueFront(int number) {
    if (Valid(number)) {
        queue_.push_front(playlist_[number - 1]);
    }
}

void MusicManager::QueueBack(int number) {
    if (Valid(number)) {
        queue_.push_back(playlist_[number - 1]);
    }
}

void MusicManager::Next() {
    if (queue_.empty()) {
        Skip(1);
        return;
    }
    Listen(queue_.front());
    queue_.pop_front();
}

void MusicManager::Listen(const Track& track) {
    history_.push_front(track);
    if (static_cast<int>(history_.size()) > limit_) {
        history_.pop_back();
    }
    ++unsaved_;
    if (unsaved_ >= interval_) {
        Save();
        unsaved_ = 0;
    }
    std::cout << track.title << '\n';
}

void MusicManager::Remove(int id) {
    history_.remove_if([id](const Track& track) {
        return track.id == id;
    });
    Save();
}

void MusicManager::Save() {
    std::ofstream file("history.txt");
    file.exceptions(std::ios::failbit | std::ios::badbit);
    for (const Track& track : history_) {
        file << track.id << " | " << track.title << " | "
             << track.singers << " | " << track.duration << '\n';
    }
    file.close();
}
