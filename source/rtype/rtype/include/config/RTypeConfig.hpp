/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** RTypeConfig
*/

#pragma once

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
