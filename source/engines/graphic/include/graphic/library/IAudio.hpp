/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IAudio
*/

#pragma once

namespace graphic::library
{
    class IAudio
    {
        public:
            /**
             * @brief Destroy the IAudio object
             */
            virtual ~IAudio() = default;

            /**
             * @brief Init the audio device
             */
            virtual auto initAudioDevice(void) -> void = 0;

            /**
             * @brief Close the audio device
             */
            virtual auto closeAudioDevice(void) -> void = 0;
    };
}
