/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PongEvent
*/

#pragma once

#include <string>
#include "network/NetworkData.hpp"

namespace rtype::events
{
    class PongEvent
    {
        public:
            /**
             * @brief Type alias for NetworkData
             */
            using NetworkData = game::network::NetworkData;

            /**
             * @brief Construct a new Pong Event object
             *
             * @param data The NetworkData object
             */
            PongEvent(const NetworkData &data);

            /**
             * @brief Destroy the Pong Event object
             */
            ~PongEvent() = default;

            /**
             * @brief Get the NetworkData object
             *
             * @return The NetworkData object
             */
            auto getData(void) const -> NetworkData;

            /**
             * @brief Set the NetworkData object
             *
             * @param data The NetworkData object
             */
            auto setData(const NetworkData &data) -> void;

        private:
            /**
             * @brief The NetworkData object
             */
            NetworkData _data;
    };
}
