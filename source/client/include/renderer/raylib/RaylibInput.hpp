/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibInput
*/

#pragma once

#include <iostream>
#include <unordered_map>
#include "interfaces/renderer/IInput.hpp"
#include "raylib.h"

namespace renderer::raylib
{
    class RaylibInput : public virtual IInput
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
            void update(void) override;

            /**
             * @brief Check if a key is pressed
             *
             * @param key The key to check
             * @return true if the key is pressed
             * @return false if the key is not pressed
             */
            auto isKeyPressed(enums::inputs::Key key) const -> bool override;

            /**
             * @brief Check if a key is down
             *
             * @param key The key to check
             * @return true if the key is down
             * @return false if the key is not down
             */
            auto isKeyDown(enums::inputs::Key key) const -> bool override;

            /**
             * @brief Check if a key is released
             *
             * @param key The key to check
             * @return true if the key is released
             * @return false if the key is not released
             */
            auto isKeyReleased(enums::inputs::Key key) const -> bool override;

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

        private:
            /**
             * @brief Map of keys and their corresponding Raylib key codes
             */
            std::unordered_map<enums::inputs::Key, int> _keyMap;
    };
};
