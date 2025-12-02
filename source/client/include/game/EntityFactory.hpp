/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** EntityFactory
*/

#pragma once
#include "ecs/Registry.hpp"

namespace game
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
            static auto createPlayer(ecs::Registry &r, float x, float y) -> void;

            /**
             * @brief Create a Wall object
             *
             * @param r
             * @param x
             * @param y
             */
            static auto createWall(ecs::Registry &r, float x, float y) -> void;

            /**
             * @brief Create a Stage Obstacle object
             *
             * @param r
             * @param x
             * @param y
             */
            static auto createStageObstacle(ecs::Registry &r, float x, float y) -> void;

            /**
             * @brief Create a Destroyable Tile object
             *
             * @param r
             * @param x
             * @param y
             */
            static auto createDestroyableTile(ecs::Registry &r, float x, float y) -> void;

        protected:
        private:
    };
}
