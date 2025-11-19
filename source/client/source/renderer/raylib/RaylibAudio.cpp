/*
** EPITECH PROJECT, 2025
** r-type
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
