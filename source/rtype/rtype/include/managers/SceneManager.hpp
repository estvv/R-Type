/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** SceneManager
*/

#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <tuple>
#include <unordered_map>
#include "config/JsonObject.hpp"
#include "core/GameEngine.hpp"
#include "logger/Logger.hpp"

namespace rtype::managers
{
    class SceneManager
    {
        public:
            /**
             * @brief Construct a new Scene Manager object
             *
             * @param engine Shared pointer to the game engine
             */
            SceneManager(const std::shared_ptr<game::core::GameEngine> &engine);

            /**
             * @brief Destroy the Scene Manager object
             */
            ~SceneManager() = default;

            /**
             * @brief Initialize the Scene Manager with configuration
             *
             * @param config Configuration JSON object
             */
            auto init(const engine::config::JsonObject &config) -> void;

            /**
             * @brief Change the current scene to the specified scene ID
             *
             * @param sceneId ID of the scene to change to
             */
            auto changeScene(int sceneId) -> void;

        private:
            /**
             * @brief Shared pointer to the game engine
             */
            std::shared_ptr<game::core::GameEngine> _engine;

            /**
             * @brief The scene paths mapped by scene I
             */
            std::unordered_map<int, std::tuple<std::string, std::string>> _scenePaths;
    };
}
