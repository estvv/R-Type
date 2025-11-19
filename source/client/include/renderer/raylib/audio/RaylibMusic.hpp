/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibMusic
*/

#pragma once

#include <string>
#include "interfaces/renderer/audio/IMusic.hpp"
#include "raylib.h"

namespace renderer::raylib::audio
{
    class RaylibMusic : public virtual renderer::audio::IMusic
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
