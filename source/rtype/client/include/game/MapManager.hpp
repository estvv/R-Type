/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MapManager
*/

#pragma once
#include "MapEntities.hpp"
#include "ecs/Registry.hpp"

namespace client::game
{
    class MapManager
    {
        public:
            /**
             * @brief Construct a new Map Manager object
             *
             */
            MapManager() = default;

            ~MapManager() = default;

            /**
             * @brief Destroy the Map Manager object
             *
             * @param registry
             * @param entity
             */
            auto spawnEntitiesFromMap(engine::ecs::Registry &registry, const std::vector<game::MapEntities> &entity) -> void;

        private:
    };
}
