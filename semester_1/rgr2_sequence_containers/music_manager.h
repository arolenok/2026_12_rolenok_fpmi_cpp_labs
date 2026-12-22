#pragma once

#include "track.h"
#include <deque>
#include <list>
#include <vector>

class MusicManager {
public:
    explicit MusicManager(int history_limit, int save_interval = 1);

    void Add(const std::string& title, const std::string& singers, int duration);
    void Play(int number);
    void Skip(int steps);
    void Swap(int first, int second);
    void QueueFront(int number);
    void QueueBack(int number);
    void Next();
    void Remove(int id);

private:
    std::vector<Track> playlist_;
    std::deque<Track> queue_;
    std::list<Track> history_;
    int current_ = 0;
    int limit_;
    int interval_;
    int unsaved_ = 0;

    bool Valid(int number) const;
    void Listen(const Track& track);
    void Save();
};
