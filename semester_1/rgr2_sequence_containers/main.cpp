#include "music_manager.h"

int main() {
    MusicManager music(3);
    music.Add("Song1", "Singer1", 261);
    music.Add("Song2", "Singer2", 220);
    music.Add("Song3", "Singer3", 267);

    music.Play(1);
    music.Skip(2);
    music.Skip(-1);
    music.Swap(1, 2);
    music.QueueBack(3);
    music.QueueFront(1);
    music.Next();
    music.Next();
    music.Next();
    music.Remove(2);
}

