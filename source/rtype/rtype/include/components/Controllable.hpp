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
             * @brief Construct a new Controllable object
             *
             * @param other The Controllable to copy
             */
            Controllable(const Controllable &other) = default;

            /**
             * @brief Construct a new Controllable object
             *
             * @param other The Controllable to move
             */
            Controllable(Controllable &&other) noexcept = default;

            /**
             * @brief Destroy the Controllable object
             */
            ~Controllable() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Controllable to copy
             * @return The updated Controllable
             */
            auto operator=(const Controllable &other) -> Controllable &;

            /**
             * @brief Assignment operator
             *
             * @param other The Controllable to move
             * @return The updated Controllable
             */
            auto operator=(Controllable &&other) noexcept -> Controllable &;

            /**
             * @brief Equality operator
             *
             * @param other The Controllable to compare
             * @return true if equal, false otherwise
             */
            auto operator==(const Controllable &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other The Controllable to compare
             * @return true if not equal, false otherwise
             */
            auto operator!=(const Controllable &other) const noexcept -> bool;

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
             * @brief Get the key map of the controllable
             *
             * @return The key map of the controllable
             */
            auto getKeyMap(void) const noexcept -> const std::unordered_map<engine::enums::Key, rtype::enums::GameAction> &;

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

            /**
             * @brief Set the key map of the controllable
             *
             * @param keyMap The new key map of the controllable
             */
            auto setKeyMap(const std::unordered_map<engine::enums::Key, rtype::enums::GameAction> &keyMap) -> void = delete;

        private:
            /**
             * @brief The speed of the controllable
             */
            float _speed;

            /**
             * @brief Whether the controllable is frozen or not
             */
            bool _isFrozen;

            std::unordered_map<engine::enums::Key, rtype::enums::GameAction> _keyMap = {{engine::enums::Key::UP, rtype::enums::GameAction::MOVE_UP},
                                                                                        {engine::enums::Key::DOWN, rtype::enums::GameAction::MOVE_DOWN},
                                                                                        {engine::enums::Key::LEFT, rtype::enums::GameAction::MOVE_LEFT},
                                                                                        {engine::enums::Key::RIGHT, rtype::enums::GameAction::MOVE_RIGHT},
                                                                                        {engine::enums::Key::SPACE, rtype::enums::GameAction::SHOOT}};
    };
}
