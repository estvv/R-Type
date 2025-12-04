/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibSound
*/

#include "graphic/raylib/audio/RaylibSound.hpp"

namespace graphic::raylib::audio
{
    RaylibSound::RaylibSound(const std::string &file) :
        _sound{LoadSound(file.c_str())}
    {
    }
}
