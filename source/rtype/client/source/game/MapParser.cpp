/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MapParser
*/

#include "game/MapParser.hpp"
#include <iostream>

namespace client::game
{
    MapParser::MapParser(const std::string &filepath) :
        _mapJson(filepath)
    {
    }

    auto MapParser::parseScreenSize() const -> ScreenSize
    {
        ScreenSize screen{};

        screen.width  = static_cast<int>(this->_mapJson["map"]["screen"]["width"]);
        screen.height = static_cast<int>(this->_mapJson["map"]["screen"]["height"]);

        return screen;
    }

    auto MapParser::parseBackground() const -> Background
    {
        Background      bg;
        BackgroundLayer layer;

        auto jsonParser = this->_mapJson["map"]["background"];

        bg.type               = static_cast<std::string>(jsonParser["type"]);
        bg.scrollingSpeed     = static_cast<float>(jsonParser["scrolling_speed"]);
        bg.scrollingDirection = static_cast<std::string>(jsonParser["scrolling_direction"]);

        for (const auto &layerJson : jsonParser["layers"]) {
            layer.speed  = static_cast<float>(layerJson["speed"]);
            layer.sprite = static_cast<std::string>(layerJson["sprite"]);
            bg.layers.push_back(layer);
        }
        return bg;
    }

    auto MapParser::parseMapEntities() const -> std::vector<game::MapEntities>
    {
        std::vector<game::MapEntities> entities;

        auto jsonParser = this->_mapJson["map"]["entities"];

        for (const auto &elementJson : jsonParser) {
            MapEntities entity{};
            entity.x            = static_cast<float>(elementJson["position"]["x"]);
            entity.y            = static_cast<float>(elementJson["position"]["y"]);
            std::string typeStr = static_cast<std::string>(elementJson["type"]);

            if (typeStr == "player") {
                entity.type = EntityType::PLAYER;
            } else if (typeStr == "enemy") {
                entity.type = EntityType::ENEMY;
            } else if (typeStr == "obstacle") {
                entity.type = EntityType::OBSTACLE;
            } else if (typeStr == "powerup") {
                entity.type = EntityType::POWERUP;
            }

            entities.push_back(entity);
        }
        return entities;
    }
}
