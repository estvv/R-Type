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
            ~Parser() = default;

            static auto fetchRequirements(const JsonObject &config) -> std::vector<std::string>;

            static auto loadTemplates(const JsonObject &config) -> std::unordered_map<std::string, EntityTemplate>;

            static auto parseSpawns(const JsonObject &config) -> std::vector<JsonObject>;
    };
}
