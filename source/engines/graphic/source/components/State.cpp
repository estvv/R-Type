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
        _currentState(initialState), _previousState(initialState), _stateTime(0.0F)
    {
    }

    State::State(State &&state) noexcept :
        _currentState(state._currentState), _previousState(state._previousState), _stateTime(state._stateTime)
    {
    }

    auto State::operator=(const State &state) -> State &
    {
        if (this != &state) {
            this->_currentState = state._currentState;
            this->_previousState = state._previousState;
            this->_stateTime = state._stateTime;
        }
        return *this;
    }

    auto State::operator=(State &&state) noexcept -> State &
    {
        if (this != &state) {
            this->_currentState = state._currentState;
            this->_previousState = state._previousState;
            this->_stateTime = state._stateTime;
        }
        return *this;
    }

    auto State::setNewState(STATE_TYPE newState) -> void
    {
        if (this->_currentState != newState) {
            this->_previousState = this->_currentState;
            this->_currentState = newState;
            this->_stateTime = 0.0F;
        }
    }

    auto State::addStateTime(float dt) -> void
    {
        this->_stateTime += dt;
    }

    auto State::getCurrentState() const -> STATE_TYPE
    {
        return this->_currentState;
    }

    auto State::getPreviousState() const -> STATE_TYPE
    {
        return this->_previousState;
    }

    auto State::getTimeState() const -> float
    {
        return this->_stateTime;
    }
}
