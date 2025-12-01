/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** PongEventType
*/

#pragma once

#include <string>
#include "network/NetworkData.hpp"

namespace events::types
{
    class PongEventType
    {
        public:
            /**
             * @brief Construct a new Pong Event Type object
             *
             * @param data The NetworkData object
             */
            PongEventType(const network::NetworkData &data);

            /**
             * @brief Destroy the Pong Event Type object
             */
            ~PongEventType() = default;

            /**
             * @brief Get the NetworkData object
             *
             * @return The NetworkData object
             */
            [[nodiscard]] auto getData(void) const -> network::NetworkData;

            /**
             * @brief Set the NetworkData object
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
