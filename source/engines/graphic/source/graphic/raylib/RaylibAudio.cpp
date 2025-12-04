/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibAudio
*/

#include "graphic/raylib/RaylibAudio.hpp"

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
}
