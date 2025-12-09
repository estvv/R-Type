/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpawnEvent
*/

#pragma once

#include <string>
#include "math/Point2D.hpp"

namespace rtype::events
{
    class SpawnEvent
    {
        public:
            /**
             * @brief Construct a new Spawn Event object
             *
             * @param data The string object
             */
            SpawnEvent(int networkID, int id, float x, float y);

            /**
             * @brief Destroy the Spawn Event object
             */
            ~SpawnEvent() = default;

            auto getNetworkID(void) const -> int;

            auto getID(void) const -> int;

            auto getPosition(void) const -> engine::math::Point2D;

            auto setPosition(const engine::math::Point2D &position) -> void;

            auto setID(int id) -> void;

            auto setNetworkID(int networkID) -> void;

        private:
            int                   _networkID;
            int                   _id;
            engine::math::Point2D _position;
    };
}
