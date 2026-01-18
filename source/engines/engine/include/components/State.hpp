/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** State
*/

#pragma once

#include <cstdint>
#include <string>

namespace engine::components
{
    class State
    {
        public:
            /**
             * @brief Construct a new State object
             *
             * @param initialState The initial state
             */
            State(std::uint8_t initialState);

            /**
             * @brief Copy constructor
             *
             * @param state The state to copy
             */
            State(const State &state) = default;

            /**
             * @brief Move constructor
             *
             * @param state The state to move
             */
            State(State &&state) noexcept;

            /**
             * @brief Destroy the State object
             */
            ~State() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param state The state to copy
             * @return A reference to this state
             */
            auto operator=(const State &state) -> State &;

            /**
             * @brief Move assignment operator
             *
             * @param state The state to move
             * @return A reference to this state
             */
            auto operator=(State &&state) noexcept -> State &;

            /**
             * @brief Set the current state
             *
             * @param newState The new state
             */
            auto setNewState(std::uint8_t newState) -> void;

            /**
             * @brief Add time to the current state
             *
             * @param dt The time to add
             */
            auto addStateTime(float dt) -> void;

            /**
             * @brief Get the current state
             *
             * @return The current state
             */
            auto getCurrentState() const -> std::uint8_t;

            /**
             * @brief Get the previous state
             *
             * @return The previous state
             */
            auto getPreviousState() const -> std::uint8_t;

            /**
             * @brief Get the time spent in the current state
             *
             * @return The time spent in the current state
             */
            auto getTimeState() const -> float;

        private:
            /**
             * @brief The current state
             */
            std::uint8_t _currentState;

            /**
             * @brief The previous state
             */
            std::uint8_t _previousState;

            /**
             * @brief The time spent in the current state
             */
            float _stateTime;
    };
}
