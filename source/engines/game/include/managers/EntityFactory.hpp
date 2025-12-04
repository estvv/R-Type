/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityFactory
*/

#pragma once

#include "components/Collider.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"
#include "ecs/Registry.hpp"

namespace game::managers
{
    class EntityFactory
    {
        public:
            /**
             * @brief Construct a new Entity Factory object
             *
             */
            EntityFactory() = default;

            ~EntityFactory() = default;

            /**
             * @brief Create a Player object
             *
             * @param r
             * @param x
             * @param y
             */
            auto createPlayer(engine::ecs::Registry &r, float x, float y) -> void;

            /**
             * @brief Create a Wall object
             *
             * @param r
             * @param x
             * @param y
             */
            auto createWall(engine::ecs::Registry &r, float x, float y) -> void;

            /**
             * @brief Create a Stage Obstacle object
             *
             * @param r
             * @param x
             * @param y
             */
            auto createStageObstacle(engine::ecs::Registry &r, float x, float y) -> void;

            /**
             * @brief Create a Destroyable Tile object
             *
             * @param r
             * @param x
             * @param y
             */
            auto createDestroyableTile(engine::ecs::Registry &r, float x, float y) -> void;

        protected:
        private:
    };
}
