/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** EntityTemplate
*/

#pragma once

#include <iostream>
#include <string>
#include <unordered_map>
#include "config/JsonObject.hpp"
#include "config/JsonObjectIterator.hpp"

namespace engine::config
{
    struct EntityTemplate
    {
            std::unordered_map<std::string, engine::config::JsonObject> componentsData;
    };

    inline auto operator<<(std::ostream &os, const EntityTemplate &tpl) -> std::ostream &
    {
        os << "EntityTemplate {\n";
        for (const auto &[compName, compData] : tpl.componentsData) {
            os << "  " << compName << ": " << compData << "\n";
        }
        os << "}";
        return os;
    }
}
