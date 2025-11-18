/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibSound
*/

#pragma once

#include <string>
#include "interfaces/renderer/audio/ISound.hpp"
#include "raylib.h"

namespace renderer::raylib::audio
{
    class RaylibSound : public renderer::audio::ISound
    {
        public:
            // Constructors
            RaylibSound(const std::string &file);

            // Destructors
            ~RaylibSound() override = default;

        private:
            // Privates attributes
            Sound _sound;
    };
};
