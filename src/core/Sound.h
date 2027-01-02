#pragma once

// one looping sound that can be switched on and off
class Sound {
public:
    explicit Sound(const char* path);
    ~Sound();
    Sound(const Sound&) = delete;
    Sound& operator=(const Sound&) = delete;

    void setPlaying(bool play);
private:
    struct Impl;            // hides miniaudio from the rest of the project
    Impl* impl = nullptr;
};