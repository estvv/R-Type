/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkID
*/

#pragma once

#include <cstdint>

namespace game::components
{
    class NetworkID
    {
        public:
            /**
             * @brief Construct a new NetworkID component
             *
             * @param id The network ID
             */
            NetworkID(uint32_t id);

            /**
             * @brief Destroy the NetworkID component
             */
            ~NetworkID() = default;

            /**
             * @brief Get the network ID
             *
             * @return uint32_t The network ID
             */
            auto getID(void) const -> uint32_t;

            /**
             * @brief Set the network ID
             *
             * @param id The new network ID
             */
            auto setID(uint32_t id) -> void;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _id;
    };
}
