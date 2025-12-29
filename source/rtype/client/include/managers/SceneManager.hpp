/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** SceneManager
*/

#pragma once

#include <string>
#include <unordered_map>
#include <memory>
#include <iostream>
#include <tuple>
#include "logger/Logger.hpp"
#include "core/GameEngine.hpp"
#include "config/JsonObject.hpp"

namespace client::managers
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
            void init(const engine::config::JsonObject &config);

            /**
             * @brief Change the current scene to the specified scene ID
             *
             * @param sceneId ID of the scene to change to
             */
            void changeScene(int sceneId);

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
