/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ColorRGBA
*/

#include "utils/ColorRGBA.hpp"

namespace engine::utils
{
    ColorRGBA::ColorRGBA(float r, float g, float b, float a) :
        _r(r), _g(g), _b(b), _a(a)
    {
    }

    auto ColorRGBA::operator==(const ColorRGBA &other) const -> bool
    {
        return (this->_r == other._r && this->_g == other._g && this->_b == other._b && this->_a == other._a);
    }

    auto ColorRGBA::operator!=(const ColorRGBA &other) const -> bool
    {
        return !(*this == other);
    }

    auto ColorRGBA::operator+(const ColorRGBA &other) const -> ColorRGBA
    {
        return {this->_r + other._r, this->_g + other._g, this->_b + other._b, this->_a + other._a};
    }

    auto ColorRGBA::operator-(const ColorRGBA &other) const -> ColorRGBA
    {
        return {this->_r - other._r, this->_g - other._g, this->_b - other._b, this->_a - other._a};
    }

    auto ColorRGBA::operator*(float coeff) const -> ColorRGBA
    {
        return {this->_r * coeff, this->_g * coeff, this->_b * coeff, this->_a * coeff};
    }

    auto ColorRGBA::operator/(float coeff) const -> ColorRGBA
    {
        return {this->_r / coeff, this->_g / coeff, this->_b / coeff, this->_a / coeff};
    }

    auto ColorRGBA::getR(void) const -> float
    {
        return this->_r;
    }

    auto ColorRGBA::getG(void) const -> float
    {
        return this->_g;
    }

    auto ColorRGBA::getB(void) const -> float
    {
        return this->_b;
    }

    auto ColorRGBA::getA(void) const -> float
    {
        return this->_a;
    }

    auto ColorRGBA::setR(float r) -> void
    {
        this->_r = r;
    }

    auto ColorRGBA::setG(float g) -> void
    {
        this->_g = g;
    }

    auto ColorRGBA::setB(float b) -> void
    {
        this->_b = b;
    }

    auto ColorRGBA::setA(float a) -> void
    {
        this->_a = a;
    }
}
