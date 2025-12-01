/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibMusic
*/

#pragma once

#include <string>
#include "graphic/library/audio/IMusic.hpp"
#include "raylib.h"

namespace graphic::raylib::audio
{
    class RaylibMusic : public virtual library::audio::IMusic
    {
        public:
            /**
             * @brief Construct a new Raylib Music object
             *
             * @param file The music file path
             */
            RaylibMusic(const std::string &file);

            /**
             * @brief Destroy the Raylib Music object
             */
            ~RaylibMusic() override = default;

        private:
            /**
             * @brief The Raylib Music instance
             */
            Music _music;
    };
}
