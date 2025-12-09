/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** NetworkID
*/

#pragma once

#include <cstddef>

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
            NetworkID(int id);

            /**
             * @brief Destroy the NetworkID component
             */
            ~NetworkID() = default;

            /**
             * @brief Get the network ID
             *
             * @return int The network ID
             */
            auto getID(void) const -> int;

            /**
             * @brief Set the network ID
             *
             * @param id The new network ID
             */
            auto setID(int id) -> void;

        private:
            /**
             * @brief The network ID
             */
            int _id;
    };
}
