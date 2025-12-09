/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpawnEvent
*/

#pragma once

#include <string>
#include "events/Event.hpp"
#include "math/Point2D.hpp"

namespace rtype::events
{
    class SpawnEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Spawn Event object
             *
             * @param data The string object
             */
            SpawnEvent(EventOrigin origin, int networkID, int id, float x, float y);

            /**
             * @brief Destroy the Spawn Event object
             */
            ~SpawnEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return int The network ID
             */
            auto getNetworkID(void) const -> int;

            /**
             * @brief Get the ID object
             *
             * @return int The ID
             */
            auto getID(void) const -> int;

            /**
             * @brief Get the Position object
             *
             * @return engine::math::Point2D The position
             */
            auto getPosition(void) const -> engine::math::Point2D;

            /**
             * @brief Set the Position object
             *
             * @param position The new position
             */
            auto setPosition(const engine::math::Point2D &position) -> void;

            /**
             * @brief Set the ID object
             *
             * @param id The new ID
             */
            auto setID(int id) -> void;

            /**
             * @brief Set the Network ID object
             *
             * @param networkID The new network ID
             */
            auto setNetworkID(int networkID) -> void;

        private:
            /**
             * @brief The network ID of the entity to spawn
             */
            int _networkID;

            /**
             * @brief The ID of the entity to spawn
             */
            int _id;

            /**
             * @brief The position where to spawn the entity
             */
            engine::math::Point2D _position;
    };

    /**
     * @brief Stream insertion operator for SpawnEvent
     *
     * @param os The output stream
     * @param event The SpawnEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const SpawnEvent &event) -> std::ostream &;
}
