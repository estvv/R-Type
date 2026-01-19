/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Loot.hpp
*/

#pragma once

namespace rtype::components
{
    class Loot
    {
        public:
            /**
             * @brief Construct a new Loot object
             */
            Loot();

            /**
             * @brief Destroy the Loot object
             */
            ~Loot() = default;

            /**
             * @brief Construct a new Loot object
             *
             * @param other the loot to copy
             */
            Loot(const Loot &other) = default;

            /**
             * @brief Construct a new Loot object
             *
             * @param other the loot to move
             */
            Loot(Loot &&other) noexcept = default;

            /**
             * @brief Assignment operator
             *
             * @param other the loot to copy
             * @return Loot&
             */
            auto operator=(const Loot &other) -> Loot & = default;

            /**
             * @brief Assignment operator
             *
             * @param other the loot to move
             * @return Loot&
             */
            auto operator=(Loot &&other) noexcept -> Loot & = default;
    };
}
