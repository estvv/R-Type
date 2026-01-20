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
        auto it = this->_sounds.find(id);

        if (it == this->_sounds.end()) {
            return;
        }

        if (this->_soundLoop.find(id) != this->_soundLoop.end() && this->_soundLoop[id]) {
            it->second->play();

        } else {
            it->second->play();
        }
    }

    auto RaylibAudio::setSoundLoop(const std::string &key, bool loop) -> void
    {
        this->_soundLoop[key] = loop;
    }
}
