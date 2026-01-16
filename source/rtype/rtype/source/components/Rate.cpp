/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** Rate
*/

#include "components/Rate.hpp"

namespace rtype::components
{
    Rate::Rate(float rate) :
        _rate(rate)
    {
    }

    Rate::Rate(Rate &&other) noexcept :
        _rate(other._rate)
    {
    }

    auto Rate::operator=(const Rate &other) -> Rate &
    {
        if (this != &other) {
            this->_rate = other._rate;
        }
        return *this;
    }

    auto Rate::operator=(Rate &&other) noexcept -> Rate &
    {
        if (this != &other) {
            this->_rate = other._rate;
        }
        return *this;
    }

    auto Rate::getRate() const -> float
    {
        return this->_rate;
    }

    auto Rate::setRate(float rate) -> void
    {
        this->_rate = rate;
    }
}
