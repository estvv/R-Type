/*
** EPITECH PROJECT, 2026
** RTYPE_second
** File description:
** Animation
*/

#pragma once

// #include "components/State.hpp"

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace graphic::components
{
    class Animation
    {
        public:
            /**
             * @brief Construct a new Animation object
             */
            Animation() = default;

            /**
             * @brief Construct a new Animation object
             *
             * @param width The width of a single frame
             * @param height The height of a single frame
             * @param nbFrame The number of frames in the animation
             * @param speed The speed of the animation
             * @param loop Whether the animation should loop
             */
            Animation(std::string key, int width, int height, int nbFrame, float speed, bool loop, int offsetX, int offsetY);

            /**
             * @brief Construct a new Animation object
             *
             * @param other The Animation to copy
             */
            Animation(const Animation &other) = default;

            /**
             * @brief Construct a new Animation object
             *
             * @param other The Animation to move
             */
            Animation(Animation &&other) noexcept = default;

            /**
             * @brief Destroy the Animation object
             */
            ~Animation() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Animation to copy
             * @return The updated Animation
             */
            auto operator=(const Animation &other) -> Animation &;

            /**
             * @brief Assignment operator
             *
             * @param other The Animation to move
             * @return The updated Animation
             */
            auto operator=(Animation &&other) noexcept -> Animation &;

            /**
             * @brief Equality operator
             *
             * @param other The Animation to compare
             * @return true if equal, false otherwise
             */
            auto operator==(const Animation &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other The Animation to compare
             * @return true if not equal, false otherwise
             */
            auto operator!=(const Animation &other) const noexcept -> bool;

            /**
             * @brief Add a new animation state
             *
             * @param state The state to add
             * @param x The X position of the animation
             * @param y The Y position of the animation
             * @param width The width of the animation
             * @param height The height of the animation
             * @param framesCount The number of frames in the animation
             * @param duration The duration of the animation
             * @param loop Whether the animation should loop
             */
            auto addAnimation(std::uint8_t state, float x, float y, float width, float height, int framesCount, float duration, bool loop) -> void;

            /**
             * @brief Get the animation data for the given state
             *
             * @param state The state to get
             * @return The animation data
             */
            auto getAnimation(std::uint8_t state) const -> std::vector<float>;

            /**
             * @brief Play the animation for the given state
             *
             * @param state The state to play
             */
            auto playAnimation(std::uint8_t state) -> void;

            /**
             * @brief Get the width of a frame
             *
             * @return The width of a frame
             */
            auto getWidth(void) const -> int;

            /**
             * @brief Get the height of a frame
             *
             * @return The height of a frame
             */
            auto getHeight(void) const -> int;

            /**
             * @brief Get the number of frames in the animation
             *
             * @return The number of frames in the animation
             */
            auto getNbFrame(void) const -> int;

            /**
             * @brief Get the speed of the animation
             *
             * @return The speed of the animation
             */
            auto getSpeed(void) const -> float;

            /**
             * @brief Get the current frame of the animation
             *
             * @return The current frame of the animation
             */
            auto getCurrentFrame(void) const -> int;

            /**
             * @brief Get the elapsed time of the animation
             *
             * @return The elapsed time of the animation
             */
            auto getElapsedTime(void) const -> float;

            /**
             * @brief Get the current X position of the animation
             *
             * @return The current X position of the animation
             */
            auto getCurrentX(void) const -> float;

            /**
             * @brief Get the current Y position of the animation
             *
             * @return The current Y position of the animation
             */
            auto getCurrentY(void) const -> float;

            /**
             * @brief Get the X offset of the animation
             *
             * @return The X offset of the animation
             */
            auto getOffsetX(void) const -> int;

            /**
             * @brief Get the Y offset of the animation
             *
             * @return The Y offset of the animation
             */
            auto getOffsetY(void) const -> int;

            /**
             * @brief Get the key of the animation
             *
             * @return The key of the animation
             */
            auto getKey(void) const -> std::string;

            /**
             * @brief Get the current state of the animation
             *
             * @return The current state of the animation
             */
            auto getCurrentState(void) const -> std::uint8_t;

            /**
             * @brief Check if the animation is looping
             *
             * @return true if the animation is looping, false otherwise
             */
            auto isLooping(void) const -> bool;

            /**
             * @brief Set the width of a frame
             *
             * @param width The width of a frame
             */
            auto setWidth(int width) -> void;

            /**
             * @brief Set the height of a frame
             *
             * @param height The height of a frame
             */
            auto setHeight(int height) -> void;

            /**
             * @brief Set the number of frames in the animation
             *
             * @param nbFrame The number of frames in the animation
             */
            auto setNbFrame(int nbFrame) -> void;

            /**
             * @brief Set the speed of the animation
             *
             * @param speed The speed of the animation
             */
            auto setSpeed(float speed) -> void;

            /**
             * @brief Set the current frame of the animation
             *
             * @param frame The current frame of the animation
             */
            auto setCurrentFrame(int frame) -> void;

            /**
             * @brief Set the elapsed time of the animation
             *
             * @param time The elapsed time of the animation
             */
            auto setElapsedTime(float time) -> void;

            /**
             * @brief Set the current X position of the animation
             *
             * @param x The current X position of the animation
             */
            auto setCurrentX(float x) -> void;

            /**
             * @brief Set the current Y position of the animation
             *
             * @param y The current Y position of the animation
             */
            auto setCurrentY(float y) -> void;

            /**
             * @brief Set the looping state of the animation
             *
             * @param loop true to loop the animation, false to play once
             */
            auto setLooping(bool loop) -> void;
            /**
             * @brief Set the Y offset of the animation
             *
             * @param offsetY The Y offset of the animation
             */
            auto setOffsetX(int offsetX) -> void;

            /**
             * @brief Set the Y offset of the animation
             *
             * @param offsetY The Y offset of the animation
             */
            auto setOffsetY(int offsetY) -> void;

            /**
             * @brief Set the key of the animation
             *
             * @param key The key of the animation
             */
            auto setKey(const std::string &key) -> void;

        private:
            /**
             * @brief The key of the animation
             */
            std::string _key;

            /**
             * @brief The width of a frame
             */
            int _width = 0;

            /**
             * @brief The height of a frame
             */
            int _height = 0;

            /**
             * @brief The number of frames in the animation
             */
            int _nbFrame = 0;

            /**
             * @brief The speed of the animation
             */
            float _speed = 0.0F;

            /**
             * @brief Whether the animation should loop
             */
            bool _loop = true;

            /**
             * @brief The X offset of the animation
             */
            int _offsetX = 0;

            /**
             * @brief The Y offset of the animation
             */
            int _offsetY = 0;

            /**
             * @brief The current frame of the animation
             */
            int _currentFrame = 0;

            /**
             * @brief The elapsed time of the animation
             */
            float _elapsedTime = 0.0F;

            /**
             * @brief The current X position of the animation
             */
            float _currentX = 0.0F;

            /**
             * @brief The current Y position of the animation
             */
            float _currentY = 0.0F;

            /**
             * @brief The current state of the animation
             */
            std::uint8_t _currentState = 0;

            /**
             * @brief The animations mapped by state
             */
            std::unordered_map<std::uint8_t, std::vector<float>> _animations;
    };
}
