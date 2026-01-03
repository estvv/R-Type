/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Layer
*/

#include "Layer.hpp"

namespace engine::components
{
    Layer::Layer(float value) :
        _value(value)
    {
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
