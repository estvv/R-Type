/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibSound
*/

#include "raylib/audio/RaylibSound.hpp"
#include <iostream>
#include <filesystem>

namespace graphic::raylib::audio
{
    RaylibSound::RaylibSound(const std::string &file) :
        _sound{LoadSound(file.c_str())}
    {
        std::cout << "cc" << std::endl;
        std::cout << "[DEBUG AUDIO] Trying to load: " << std::filesystem::absolute(file) << std::endl;

        if (!std::filesystem::exists(file)) {
            std::cerr << "[ERROR AUDIO] File NOT FOUND at path: " << std::filesystem::current_path() / file << std::endl;
        }

        _sound = LoadSound(file.c_str());

        if (_sound.stream.buffer == nullptr) {
            std::cerr << "[ERROR AUDIO] LoadSound failed! AudioDeviceReady: " << (IsAudioDeviceReady() ? "YES" : "NO") << std::endl;
        }
    }

    auto RaylibSound::getSound(void) -> Sound
    {
        return this->_sound;
    }

    auto RaylibSound::play(void) -> void
    {
        PlaySound(this->_sound);
    }
}
