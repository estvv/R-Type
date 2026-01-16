/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DevDirectConnectEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class DevDirectConnectEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Dev Direct Connect Event object
             *
             * @param origin The origin of the event
             * @param mapId The ID of the map to connect to
             * @param endpoint The endpoint of the developer (optional)
             */
            DevDirectConnectEvent(enums::EventOrigin origin, uint8_t mapId, const game::network::Endpoint &endpoint = game::network::Endpoint());

            /**
             * @brief Destroy the Dev Direct Connect Event object
             */
            ~DevDirectConnectEvent() = default;

            /**
             * @brief Get the Map ID object
             *
             * @return uint8_t
             */
            auto getMapId(void) const -> uint8_t;

            /**
             * @brief Get the Endpoint object
             *
             * @return The endpoint object
             */
            auto getEndpoint(void) const -> game::network::Endpoint;

            /**
             * @brief Set the Map ID object
             *
             * @param mapId The ID of the map to connect to
             */
            auto setMapId(uint8_t mapId) -> void = delete;

        private:
            /**
             * @brief The ID of the map to connect to
             */
            uint8_t _mapId;

            /**
             * @brief The endpoint object
             */
            game::network::Endpoint _endpoint;
    };

    /**
     * @brief Stream insertion operator for DevDirectConnectEvent
     *
     * @param os Output stream
     * @param event DevDirectConnectEvent to insert into the stream
     * @return Reference to the output stream
     */
    auto operator<<(std::ostream &os, const DevDirectConnectEvent &event) -> std::ostream &;
}
