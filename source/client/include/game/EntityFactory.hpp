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
            EntityFactory();

            /**
             * @brief Create a Player object
             *
             * @param r
             * @param x
             * @param y
             */
            auto createPlayer(ecs::Registry &r, float x, float y) -> void;

            /**
             * @brief Create a Wall object
             *
             * @param r
             * @param x
             * @param y
             */
            auto createWall(ecs::Registry &r, float x, float y) -> void;

            /**
             * @brief Create a Stage Obstacle object
             *
             * @param r
             * @param x
             * @param y
             */
            auto createStageObstacle(ecs::Registry &r, float x, float y) -> void;

            /**
             * @brief Create a Destroyable Tile object
             *
             * @param r
             * @param x
             * @param y
             */
            auto createDestroyableTile(ecs::Registry &r, float x, float y) -> void;

        protected:
        private:
    };
}
