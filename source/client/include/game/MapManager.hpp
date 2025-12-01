/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** MapManager
*/

#pragma once
#include "MapEntities.hpp"
#include "ecs/Registry.hpp"

namespace game
{
    class MapManager
    {
        public:
            /**
             * @brief Construct a new Map Manager object
             *
             */
            MapManager();

            /**
             * @brief Destroy the Map Manager object
             *
             * @param registry
             * @param entity
             */
            auto spawnEntitiesFromMap(ecs::Registry &registry, const std::vector<game::MapEntities> &entity) -> void;

        private:
    };
}
