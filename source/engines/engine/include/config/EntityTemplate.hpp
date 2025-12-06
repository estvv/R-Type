/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** EntityTemplate
*/

#pragma once

#include <unordered_map>
#include <string>
#include "config/JsonObject.hpp"

namespace engine::config
{
    struct EntityTemplate {
        std::unordered_map<std::string, engine::config::JsonObject> componentsData;
    };
}
