/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Parser
*/

#pragma once

#include <unordered_map>
#include <functional>
#include <string>
#include "ecs/Registry.hpp"
#include "config/JsonObject.hpp"
#include "config/JsonObjectIterator.hpp"
#include "managers/ComponentFactory.hpp"
#include "config/EntityTemplate.hpp"

namespace engine::config
{
    class Parser
    {
        public:
            ~Parser() = default;

            static auto fetchRequirements(const JsonObject &config) -> std::vector<std::string>;

            static auto loadTemplates(const JsonObject &config) -> std::unordered_map<std::string, EntityTemplate>;
    };
}
