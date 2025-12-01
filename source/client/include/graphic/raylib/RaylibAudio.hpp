/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibAudio
*/

#pragma once

#include "graphic/library/IAudio.hpp"
#include "raylib.h"

namespace graphic::raylib
{
    class RaylibAudio : public virtual library::IAudio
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
