/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibAudio
*/

#include "renderer/raylib/RaylibAudio.hpp"

namespace renderer::raylib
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
