/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibSound
*/

#include "renderer/raylib/audio/RaylibSound.hpp"

namespace renderer::raylib::audio
{
    RaylibSound::RaylibSound(const std::string &file) :
        _sound{LoadSound(file.c_str())}
    {
    }
}
