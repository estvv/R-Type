/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibAudio
*/

#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include "library/IAudio.hpp"
#include "raylib.h"
#include "raylib/audio/RaylibSound.hpp"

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

            /**
             * @brief Load a sound from a file
             *
             * @param filePath The path to the sound file
             * @return unsigned int The ID of the loaded sound
             */
            auto loadSound(const std::string &id, const std::string &filePath) -> void override;

            /**
             * @brief Play a sound
             *
             * @param id The ID of the sound to play
             */
            auto playSound(const std::string &id) -> void override;

            /**
             * @brief Set whether a sound should loop
             *
             * @param id The ID of the sound
             * @param loop True to set the sound to loop, false otherwise
             */
            auto setSoundLoop(const std::string &key, bool loop) -> void override;

        private:
            /**
             * @brief A map of loaded sounds
             */
            std::unordered_map<std::string, std::shared_ptr<audio::RaylibSound>> _sounds;

            /**
             * @brief A map to track if a sound is set to loop
             */
            std::unordered_map<std::string, bool> _soundLoop;
    };
}
