/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Parser
*/

#pragma once

#include <functional>
#include <string>
#include <unordered_map>
#include "config/EntityTemplate.hpp"
#include "config/JsonObject.hpp"
#include "config/JsonObjectIterator.hpp"
#include "ecs/Registry.hpp"
#include "managers/ComponentFactory.hpp"

namespace engine::config
{
    class Parser
    {
        public:
            /**
             * @brief Destroy the Parser object
             */
            ~Parser() = default;

            /**
             * @brief Fetch the list of required components from the configuration
             *
             * @param config Configuration JSON object
             * @return List of required component names
             */
            static auto fetchRequirements(const JsonObject &config) -> std::vector<std::string>;

            /**
             * @brief Load entity templates from the configuration
             *
             * @param config Configuration JSON object
             * @return Map of template names to EntityTemplate objects
             */
            static auto loadTemplates(const JsonObject &config) -> std::unordered_map<std::string, EntityTemplate>;

            /**
             * @brief Parse spawn configurations from the JSON object
             *
             * @param config Configuration JSON object
             * @return Vector of JsonObject representing spawn configurations
             */
            static auto parseSpawns(const JsonObject &config) -> std::vector<JsonObject>;
    };
}
