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
    class RaylibMusic : public renderer::audio::IMusic
    {
        public:
            // Constructors
            RaylibMusic(const std::string &file);

            // Destructors
            ~RaylibMusic() override = default;

        private:
            // Privates attributes
            Music _music;
    };
};
