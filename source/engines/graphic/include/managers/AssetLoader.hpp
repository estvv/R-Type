/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** AssetLoader
*/

#pragma once

#include <memory>
#include <string>
#include "config/JsonObject.hpp"
#include "library/IAudio.hpp"
#include "library/IRender.hpp"
#include "logger/Logger.hpp"

namespace graphic::managers
{
    class AssetLoader
    {
        public:
            /**
             * @brief Load textures from config file
             *
             * @param render
             * @param config
             */
            static auto loadTextures(const std::shared_ptr<graphic::library::IRender> &render, const engine::config::JsonObject &config) -> void;

            /**
             * @brief Load sounds from config file
             *
             * @param audio
             * @param config
             */
            static auto loadSounds(const std::shared_ptr<graphic::library::IAudio> &audio, const engine::config::JsonObject &config) -> void;
    };
}
