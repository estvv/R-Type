/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IAudio
*/

#pragma once
#include <string>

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

            /**
             * @brief Load a sound from a file
             *
             * @param id The ID to associate with the loaded sound
             * @param filePath The path to the sound file
             */
            virtual auto loadSound(const std::string &id, const std::string &filePath) -> void = 0;

            /**
             * @brief Play a sound
             *
             * @param id The ID of the sound to play
             */
            virtual auto playSound(const std::string &id) -> void = 0;

            /**
             * @brief Set whether a sound should loop
             *
             * @param id The ID of the sound
             * @param loop True to set the sound to loop, false otherwise
             */
            virtual auto setSoundLoop(const std::string &key, bool loop) -> void = 0;
    };
}
