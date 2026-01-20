/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AssetLoader
*/

#include "managers/AssetLoader.hpp"

namespace graphic::managers
{
    auto AssetLoader::loadTextures(const std::shared_ptr<graphic::library::IRender> &render, const engine::config::JsonObject &config) -> void
    {
        try {
            auto spritesSection = config["sprites"];
            auto keys = spritesSection.getKeys();

            for (const auto &key : keys) {
                std::string path = static_cast<std::string>(spritesSection[key]);

                render->loadTexture(key, path);

                engine::logger::Logger::debug("Texture loaded: " + key + " (" + path + ")");
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not load sprites: " + std::string(e.what()));
        }
    }

    auto AssetLoader::loadSounds(const std::shared_ptr<graphic::library::IAudio> &audio, const engine::config::JsonObject &config) -> void
    {
        try {
            auto soundsSection = config["sounds"];
            auto keys = soundsSection.getKeys();

            for (const auto &key : keys) {
                auto soundConfig = soundsSection[key];
                std::string path = static_cast<std::string>(soundConfig["path"]);
                bool loop = static_cast<bool>(soundConfig["loop"]);

                audio->loadSound(key, path);
                audio->setSoundLoop(key, loop);

                engine::logger::Logger::debug("Sound loaded: " + key + " (" + path + ")");
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not load sounds: " + std::string(e.what()));
        }
    }
}
