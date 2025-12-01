/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** PingEventType
*/

#pragma once

#include <string>
#include "network/NetworkData.hpp"

namespace events::types
{
    class PingEventType
    {
        public:
            /**
             * @brief Construct a new Ping Event Type object
             *
             * @param data The NetworkData object
             */
            PingEventType(const network::NetworkData &data);

            /**
             * @brief Destroy the Ping Event Type object
             */
            ~PingEventType() = default;

            /**
             * @brief Get the Data object
             *
             * @return network::NetworkData The NetworkData object
             */
            [[nodiscard]] auto getData(void) const -> network::NetworkData;

            /**
             * @brief Set the Data object
             *
             * @param data The NetworkData object
             */
            auto setData(const network::NetworkData &data) -> void;

        private:
            /**
             * @brief The NetworkData object
             */
            network::NetworkData _data;
    };
}
