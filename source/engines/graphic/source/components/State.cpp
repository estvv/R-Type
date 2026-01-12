/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** State
*/

#include "components/State.hpp"

namespace graphic::components
{
    State::State(STATE_TYPE initialState) :
        _currentState(initialState)
    {
    }

    auto State::setState(STATE_TYPE newState) -> void
    {
        this->_currentState = newState;
    }

    auto State::getState() const -> STATE_TYPE
    {
        return this->_currentState;
    }
}
