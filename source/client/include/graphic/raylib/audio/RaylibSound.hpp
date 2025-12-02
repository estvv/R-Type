/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibSound
*/

#pragma once

#include <string>
#include "graphic/library/audio/ISound.hpp"
#include "raylib.h"

namespace graphic::raylib::audio
{
    class RaylibSound : public virtual library::audio::ISound
    {
        public:
            /**
             * @brief Construct a new Raylib Sound object
             *
             * @param file The sound file path
             */
            RaylibSound(const std::string &file);

            /**
             * @brief Destroy the Raylib Sound object
             */
            ~RaylibSound() override = default;

        private:
            /**
             * @brief The Raylib Sound instance
             */
            Sound _sound;
    };
}
