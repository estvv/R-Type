/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** State
*/

#pragma once

#include <cstdint>
#include <string>

enum STATE_TYPE : std::uint8_t
{
    IDLE,
    MOVE,
    ATTACK,
    DIE,
    JUMP
};

namespace graphic::components
{
    class State
    {
        public:
            /**
             * @brief Construct a new State object
             *
             * @param initialState The initial state
             */
            State(STATE_TYPE initialState);

            /**
             * @brief Destroy the State object
             */
            ~State() = default;

            /**
             * @brief Set the current state
             *
             * @param newState The new state
             */
            auto setState(STATE_TYPE newState) -> void;

            /**
             * @brief Get the current state
             *
             * @return The current state
             */
            auto getState() const -> STATE_TYPE;

        private:
            /**
             * @brief The current state
             */
            STATE_TYPE _currentState;
    };
}
