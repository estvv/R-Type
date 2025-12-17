/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AssetLoader
*/

#pragma once

#include <memory>
#include <string>
#include "config/JsonObject.hpp"
#include "library/IRender.hpp"
#include "logger/Logger.hpp"

namespace graphic::managers
{
    class AssetLoader
    {
        public:
            static auto loadTextures(const std::shared_ptr<graphic::library::IRender> &render, const engine::config::JsonObject &config) -> void;
    };
}
