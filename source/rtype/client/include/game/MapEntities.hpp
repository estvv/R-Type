/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MapEntities
*/

#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace client::game
{
    /**
     * @brief Entities types enumeration
     *
     */
    enum class EntityType : uint8_t
    {
        PLAYER,
        ENEMY,
        OBSTACLE,
        POWERUP
    };

    /**
     * @brief Map Entities structure
     *
     */
    struct MapEntities
    {
            float      x;
            float      y;
            EntityType type;

            auto operator<(const MapEntities &other) const
            {
                return x == other.x && y == other.y && type == other.type;
            }
    };

    /**
     * @brief Screen size structure
     *
     */
    struct ScreenSize
    {
            int width;
            int height;
    };

    /**
     * @brief Background layer structure
     *
     */
    struct BackgroundLayer
    {
            float       speed;
            std::string sprite;
    };

    /**
     * @brief Background global structure
     *
     */
    struct Background
    {
            std::string                  type;
            std::vector<BackgroundLayer> layers;
            double                       scrollingSpeed;
            std::string                  scrollingDirection;
    };
}
