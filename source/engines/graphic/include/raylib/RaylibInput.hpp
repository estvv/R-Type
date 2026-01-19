/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** RaylibInput
*/

#pragma once

#include <iostream>
#include <unordered_map>
#include "library/IInput.hpp"
#include "raylib.h"

namespace graphic::raylib
{
    class RaylibInput : public virtual library::IInput
    {
        public:
            /**
             * @brief Construct a new Raylib Input object
             */
            RaylibInput();

            /**
             * @brief Destroy the Raylib Input object
             */
            ~RaylibInput() override = default;

            /**
             * @brief Update the input states
             */
            auto update(void) -> void override;

            /**
             * @brief Check if a key is pressed
             *
             * @param key The key to check
             * @return true if the key is pressed
             * @return false if the key is not pressed
             */
            auto isKeyPressed(engine::enums::Key key) const -> bool override;

            /**
             * @brief Check if a key is down
             *
             * @param key The key to check
             * @return true if the key is down
             * @return false if the key is not down
             */
            auto isKeyDown(engine::enums::Key key) const -> bool override;

            /**
             * @brief Check if a key is released
             *
             * @param key The key to check
             * @return true if the key is released
             * @return false if the key is not released
             */
            auto isKeyReleased(engine::enums::Key key) const -> bool override;

            /**
             * @brief Check if a mouse button is pressed
             *
             * @param button The mouse button to check
             * @return true if the mouse button is pressed
             * @return false if the mouse button is not pressed
             */
            auto isMouseButtonPressed(int button) const -> bool override;

            /**
             * @brief Check if a mouse button is released
             *
             * @param button The mouse button to check
             * @return true if the mouse button is released
             * @return false if the mouse button is not released
             */
            auto isMouseButtonReleased(int button) const -> bool override;

            /**
             * @brief Get the mouse X position
             *
             * @return The mouse X position
             */
            auto getMouseX(void) const -> int override;

            /**
             * @brief Get the mouse Y position
             *
             * @return The mouse Y position
             */
            auto getMouseY(void) const -> int override;

            /**
             * @brief Get the current mouse position as a Vector2D
             *
             * @return The current mouse position
             */
            auto getMousePosition(void) const -> engine::math::Vector2D<float> override;

        private:
            /**
             * @brief Map of keys and their corresponding Raylib key codes
             */
            std::unordered_map<engine::enums::Key, int> _keyMap;
    };
}
