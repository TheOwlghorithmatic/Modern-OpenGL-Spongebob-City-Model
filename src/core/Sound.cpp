#include "Sound.h"
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>
#include <iostream>

struct Sound::Impl {
    ma_engine engine;
    ma_sound sound;
};

Sound::Sound(const char* path) {
    Impl* p = new Impl();
    if (ma_engine_init(nullptr, &p->engine) != MA_SUCCESS) {
        std::cout << "Failed to start audio\n";
        delete p;
        return;
    }
    if (ma_sound_init_from_file(&p->engine, path, 0, nullptr, nullptr, &p->sound) != MA_SUCCESS) {
        std::cout << "Failed to load sound: " << path << "\n";
        ma_engine_uninit(&p->engine);
        delete p;
        return;
    }
    ma_sound_set_looping(&p->sound, MA_TRUE);
    impl = p;
}

Sound::~Sound() {
    if (!impl) return;
    ma_sound_uninit(&impl->sound);
    ma_engine_uninit(&impl->engine);
    delete impl;
}

void Sound::setPlaying(bool play) {
    if (!impl || play == (ma_sound_is_playing(&impl->sound) == MA_TRUE)) return;
    if (play) {
        ma_sound_start(&impl->sound);
    } else {
        ma_sound_stop(&impl->sound);
        ma_sound_seek_to_pcm_frame(&impl->sound, 0);
    }
}