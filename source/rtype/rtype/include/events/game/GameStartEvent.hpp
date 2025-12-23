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
             * @param networkId The network ID of the entity
             * @param x The x value
             * @param y The y value
             */
            GameStartEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t playerCounter);

            /**
             * @brief Destroy the Game Start Event object
             */
            ~GameStartEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return int The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Player Counter object
             *
             * @return uint8_t The player counter
             */
            auto getPlayerCounter(void) const -> uint8_t;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId int
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Player Counter object
             *
             * @param playerCounter uint8_t
             */
            auto setPlayerCounter(uint8_t playerCounter) -> void = delete;

        private:
            /**
             * @brief The network ID of the entity
             */
            uint32_t _networkId;

            /**
             * @brief The player counter
             */
            uint8_t _playerCounter;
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
