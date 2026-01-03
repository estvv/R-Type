/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IInput
*/

#pragma once

#include "enums/Key.hpp"
#include "math/Vector2D.hpp"

namespace graphic::library
{
    class IInput
    {
        public:
            /**
             * @brief Destroy the IInput object
             */
            virtual ~IInput() = default;

            /**
             * @brief Update the input states
             */
            virtual auto update(void) -> void = 0;

            /**
             * @brief Check if a key is currently pressed
             *
             * @param key The key to check
             * @return true if the key is pressed
             * @return false if the key is not pressed
             */
            virtual auto isKeyPressed(engine::enums::Key key) const -> bool = 0;

            /**
             * @brief Check if a key is currently down
             *
             * @param key The key to check
             * @return true if the key is down
             * @return false if the key is not down
             */
            virtual auto isKeyDown(engine::enums::Key key) const -> bool = 0;

            /**
             * @brief Check if a key is currently released
             *
             * @param key The key to check
             * @return true if the key is released
             * @return false if the key is not released
             */
            virtual auto isKeyReleased(engine::enums::Key key) const -> bool = 0;

            /**
             * @brief Check if a mouse button is currently pressed
             *
             * @param button The mouse button to check
             * @return true if the mouse button is pressed
             * @return false if the mouse button is not pressed
             */
            virtual auto isMouseButtonPressed(int button) const -> bool = 0;

            /**
             * @brief Check if a mouse button is currently released
             *
             * @param button The mouse button to check
             * @return true if the mouse button is released
             * @return false if the mouse button is not released
             */
            virtual auto isMouseButtonReleased(int button) const -> bool = 0;

            /**
             * @brief Get the current mouse X position
             *
             * @return The current mouse X position
             */
            virtual auto getMouseX(void) const -> int = 0;

            /**
             * @brief Get the current mouse Y position
             *
             * @return The current mouse Y position
             */
            virtual auto getMouseY(void) const -> int = 0;

            /**
             * @brief Get the current mouse position as a Vector2D
             *
             * @return The current mouse position
             */
            virtual auto getMousePosition(void) const -> engine::math::Vector2D<float> = 0;

    };
}
