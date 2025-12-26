/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibAudio
*/

#include "raylib/RaylibAudio.hpp"
#include <iostream>

namespace graphic::raylib
{
    auto RaylibAudio::initAudioDevice(void) -> void
    {
        InitAudioDevice();
    }

    auto RaylibAudio::closeAudioDevice(void) -> void
    {
        CloseAudioDevice();
    }

    auto RaylibAudio::loadSound(const std::string &id, const std::string &filePath) -> void
    {
        this->_sounds[id] = std::make_shared<audio::RaylibSound>(filePath);
    }

    auto RaylibAudio::playSound(const std::string &id) -> void
    {
        std::cout << "JE SUIS DANS PLAY SOUND DANS RAYLIB AUDIO: " << id << std::endl;
        auto it = this->_sounds.find(id);

        if (it != this->_sounds.end()) {
            std::cout << "[AUDIO] Playing sound: " << id << std::endl;
            it->second->play();
        } else {
            std::cout << "[AUDIO] Sound ID not found: " << id << std::endl;
        }
    }
}
