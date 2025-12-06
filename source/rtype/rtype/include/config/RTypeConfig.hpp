/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** RTypeConfig
*/

#pragma once

#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include "config/JsonObject.hpp"

namespace rtype::config
{
    struct EntityTemplate {
        std::unordered_map<std::string, engine::config::JsonObject> componentsData;
    };

    // class GameConfig
    // {
    //     public:

    //     private:
    //         float _scrollSpeed;

    //         std::vector<std::string> _componentList;

    //         std::unordered_map<std::string, EntityTemplate> _templates;
    // };
}
