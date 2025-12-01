/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibMusic
*/

#include "graphic/raylib/audio/RaylibMusic.hpp"

namespace graphic::raylib::audio
{
    RaylibMusic::RaylibMusic(const std::string &file) :
        _music{LoadMusicStream(file.c_str())}
    {
    }
}
