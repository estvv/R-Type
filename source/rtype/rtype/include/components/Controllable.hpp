/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Controllable
*/

#pragma once

#include <unordered_map>
#include "enums/GameAction.hpp"
#include "enums/Key.hpp"

namespace rtype::components
{
    /**
     * @brief Represents a controllable game entity
     */
    class Controllable
    {
        public:
            /**
             * @brief Construct a new Controllable object
             *
             * @param speed The speed of the controllable
             * @param isFrozen Whether the controllable is frozen or not
             */
            Controllable(float speed, bool isFrozen = false);

            /**
             * @brief Destroy the Controllable object
             */
            ~Controllable() = default;

            /**
             * @brief Get the Speed of the controllable
             *
             * @return The speed of the controllable
             */
            auto getSpeed(void) const noexcept -> float;

            /**
             * @brief Check if the controllable is frozen
             *
             * @return true if frozen, false otherwise
             */
            auto isFrozen(void) const noexcept -> bool;

            /**
             * @brief Set the Speed of the controllable
             *
             * @param speed The new speed of the controllable
             */
            auto setSpeed(float speed) -> void;

            /**
             * @brief Set the frozen state of the controllable
             *
             * @param isFrozen The new frozen state of the controllable
             */
            auto setFrozen(bool isFrozen) -> void;

        private:
            /**
             * @brief The speed of the controllable
             */
            float _speed;

            /**
             * @brief Whether the controllable is frozen or not
             */
            bool _isFrozen;
    };
}
