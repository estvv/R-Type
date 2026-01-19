/*
** EPITECH PROJECT, 2026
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
             * @brief Copy constructor
             *
             * @param other The other NetworkID to copy from
             */
            NetworkID(const NetworkID &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The other NetworkID to move from
             */
            NetworkID(NetworkID &&other) noexcept;

            /**
             * @brief Destroy the NetworkID component
             */
            ~NetworkID() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other The other NetworkID to copy from
             * @return Reference to this NetworkID
             */
            auto operator=(const NetworkID &other) -> NetworkID &;

            /**
             * @brief Move assignment operator
             *
             * @param other The other NetworkID to move from
             * @return Reference to this NetworkID
             */
            auto operator=(NetworkID &&other) noexcept -> NetworkID &;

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
