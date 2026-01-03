/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Layer
*/

#include "components/Layer.hpp"

namespace engine::components
{
    Layer::Layer(float value) :
        _value(value)
    {
    }

    Layer::Layer(const Layer &other) :
        _value(other._value)
    {
    }

    Layer::Layer(Layer &&other) noexcept :
        _value(other._value)
    {
    }

    auto Layer::operator=(const Layer &other) -> Layer &
    {
        if (this != &other) {
            this->_value = other._value;
        }
        return *this;
    }

    auto Layer::operator=(Layer &&other) noexcept -> Layer &
    {
        if (this != &other) {
            this->_value = other._value;
        }
        return *this;
    }

    auto Layer::getValue(void) const -> float
    {
        return this->_value;
    }

    auto Layer::setValue(float value) -> void
    {
        this->_value = value;
    }
}
