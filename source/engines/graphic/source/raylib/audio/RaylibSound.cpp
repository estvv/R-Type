/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibSound
*/

#include "raylib/audio/RaylibSound.hpp"
#include <filesystem>
#include <iostream>

namespace graphic::raylib::audio
{
    RaylibSound::RaylibSound(const std::string &file) :
        _sound{LoadSound(file.c_str())}
    {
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
