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
             * @param origin The origin of the event
             * @param networkID The network ID of the entity to spawn
             * @param id The ID of the entity to spawn
             * @param x The x position to spawn the entity
             * @param y The y position to spawn the entity
             */
            SpawnEvent(EventOrigin origin, int networkId, int id, float x, float y);

            /**
             * @brief Destroy the Spawn Event object
             */
            ~SpawnEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return int The network ID
             */
            auto getNetworkId(void) const -> int;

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
            auto setId(int id) -> void;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The new network ID
             */
            auto setNetworkId(int networkId) -> void;

        private:
            /**
             * @brief The network ID of the entity to spawn
             */
            int _networkId;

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
