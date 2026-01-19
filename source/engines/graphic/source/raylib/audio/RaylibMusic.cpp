/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** RaylibMusic
*/

#include "raylib/audio/RaylibMusic.hpp"

namespace graphic::raylib::audio
{
    RaylibMusic::RaylibMusic(const std::string &file) :
        _music{LoadMusicStream(file.c_str())}
    {
    }
}
