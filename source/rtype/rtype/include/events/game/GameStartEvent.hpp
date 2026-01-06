/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameStartEvent
*/

#pragma once

#include "events/Event.hpp"
#include "math/Point2D.hpp"

namespace rtype::events
{
    class GameStartEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Game Start Event object
             *
             * @param origin The origin of the event
             * @param mapId The ID of the map to start
             * @param controllablePlayerNetworkId The network ID of the controllable player
             */
            GameStartEvent(enums::EventOrigin origin, uint8_t mapId, uint32_t controllablePlayerNetworkId);

            /**
             * @brief Destroy the Game Start Event object
             */
            ~GameStartEvent() = default;

            /**
             * @brief Get the Map ID object
             *
             * @return The map ID
             */
            auto getMapId(void) const -> uint8_t;

            /**
             * @brief Get the Controllable Player Network Id object
             *
             * @return The controllable player network ID
             */
            auto getControllablePlayerNetworkId(void) const -> uint32_t;

            /**
             * @brief Set the Map ID object
             *
             * @param mapId The map ID to set
             */
            auto setMapId(uint8_t mapId) -> void = delete;

            /**
             * @brief Set the Controllable Player Network Id object
             *
             * @param controllablePlayerNetworkId The controllable player network ID to set
             */
            auto setControllablePlayerNetworkId(uint32_t controllablePlayerNetworkId) -> void = delete;

        private:
            /**
             * @brief The ID of the map to start
             */
            uint8_t _mapId;

            /**
             * @brief The network ID of the controllable player
             */
            uint32_t _controllablePlayerNetworkId;
    };

    /**
     * @brief Stream insertion operator for GameStartEvent
     *
     * @param os The output stream
     * @param event The GameStartEvent to insert
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const GameStartEvent &event) -> std::ostream &;
}
