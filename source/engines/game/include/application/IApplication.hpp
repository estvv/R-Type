/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IApplication
*/

#pragma once

#include <string>
#include "config/JsonObject.hpp"

namespace game::application
{
    class IApplication
    {
        public:
            /**
             * @brief Destroy the IApplication object
             */
            virtual ~IApplication() = default;

            /**
             * @brief Run the application
             */
            virtual auto run(void) -> void = 0;

            /**
             * @brief Initialize the application
             */
            virtual auto init(const std::string &configPath) -> void = 0;

        private:
            /**
             * @brief Initialize configuration from JSON object
             *
             * @param config Configuration JSON object
             */
            virtual auto _initConfig(const engine::config::JsonObject &config) -> void = 0;
    };
}
