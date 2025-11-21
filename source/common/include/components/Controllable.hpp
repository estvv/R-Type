/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Controllable
*/

#pragma once

#include <unordered_map>
#include "enums/Key.hpp"
#include "enums/GameAction.hpp"

namespace components
{
    class Controllable
    {
        public:
            Controllable(float speed, bool isFrozen = false);

            ~Controllable() = default;

            Controllable(const Controllable &other) = default;

            Controllable(Controllable &&other) noexcept = default;

            auto operator=(const Controllable &other) -> Controllable &;

            auto operator=(Controllable &&other) noexcept -> Controllable &;

            auto operator==(const Controllable &other) const noexcept -> bool;

            auto operator!=(const Controllable &other) const noexcept -> bool;

            auto getSpeed(void) const noexcept -> float;

            auto isFrozen(void) const noexcept -> bool;

            auto getKeyMap(void) const noexcept -> const std::unordered_map<enums::Key, enums::GameAction> &;

            auto setSpeed(float speed) -> void;

            auto setFrozen(bool isFrozen) -> void;

            auto setKeyMap(const std::unordered_map<enums::Key, enums::GameAction> &keyMap) -> void = delete;

        private:
            float _speed;
            bool _isFrozen;

            std::unordered_map<enums::Key, enums::GameAction> keyMap = {
                {enums::Key::UP, enums::GameAction::MOVE_UP},
                {enums::Key::DOWN, enums::GameAction::MOVE_DOWN},
                {enums::Key::LEFT, enums::GameAction::MOVE_LEFT},
                {enums::Key::RIGHT, enums::GameAction::MOVE_RIGHT},
                {enums::Key::SPACE, enums::GameAction::SHOOT}
            };
    };
}
