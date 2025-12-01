/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibMusic
*/

#include "renderer/raylib/audio/RaylibMusic.hpp"

namespace renderer::raylib::audio
{
    RaylibMusic::RaylibMusic(const std::string &file) :
        _music{LoadMusicStream(file.c_str())}
    {
    }
}
