/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** MenuID
*/

#pragma once

#include <cstdint>

namespace graphic::components
{
    class MenuID
    {
        public:
            /**
             * @brief Construct a new MenuID object
             */
            MenuID(uint32_t id);

            /**
             * @brief Construct a new MenuID object by copying another MenuID
             */
            MenuID(const MenuID &other) = default;

            /**
             * @brief Construct a new MenuID object by moving another MenuID
             */
            MenuID(MenuID &&other) noexcept;

            /**
             * @brief Destroy the MenuID object
             */
            ~MenuID() = default;

            /**
             * @brief Copy assignment operator
             */
            auto operator=(const MenuID &other) -> MenuID & = default;

            /**
             * @brief Move assignment operator
             */
            auto operator=(MenuID &&other) noexcept -> MenuID &;

            /**
             * @brief Get the ID of the menu
             *
             * @return The ID of the menu
             */
            auto getID(void) const -> uint32_t;

            /**
             * @brief Set the ID of the menu
             *
             * @param id The new ID of the menu
             */
            auto setID(uint32_t id) -> void = delete;

        private:
            /**
             * @brief The ID of the menu
             */
            uint32_t _id;
    };
}
