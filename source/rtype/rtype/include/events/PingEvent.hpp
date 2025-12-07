/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PingEvent
*/

#pragma once

#include <string>
#include "network/NetworkData.hpp"

namespace rtype::events
{
    class PingEvent
    {
        public:
            /**
             * @brief Type alias for NetworkData
             */
            using NetworkData = game::network::NetworkData;

            /**
             * @brief Construct a new Ping Event object
             *
             * @param data The NetworkData object
             */
            PingEvent(const NetworkData &data);

            /**
             * @brief Destroy the Ping Event object
             */
            ~PingEvent() = default;

            /**
             * @brief Get the Data object
             *
             * @return The NetworkData object
             */
            auto getData(void) const -> NetworkData;

            /**
             * @brief Set the Data object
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
