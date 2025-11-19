/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibAudio
*/

#pragma once

#include "interfaces/renderer/IAudio.hpp"
#include "raylib.h"

namespace renderer::raylib
{
    class RaylibAudio : public virtual IAudio
    {
        public:
            /**
             * @brief Construct a new Raylib Audio object
             */
            RaylibAudio() = default;

            /**
             * @brief Init the audio device
             */
            auto initAudioDevice(void) -> void override;

            /**
             * @brief Close the audio device
             */
            auto closeAudioDevice(void) -> void override;
    };
}
