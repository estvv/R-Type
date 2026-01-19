/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** RTypeConfig
*/

#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include "config/JsonObject.hpp"

namespace rtype::config
{
    /**
     * @brief Structure representing an entity template
     */
    struct EntityTemplate
    {
            /**
             * @brief Map of component names to their JSON data
             */
            std::unordered_map<std::string, engine::config::JsonObject> componentsData;
    };
}
