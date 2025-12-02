/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PongEvent
*/

#pragma once

#include <string>
#include "network/NetworkData.hpp"

namespace game::events
{
    class PongEvent
    {
            using NetworkData = engine::network::NetworkData;

        public:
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
            [[nodiscard]] auto getData(void) const -> NetworkData;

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
