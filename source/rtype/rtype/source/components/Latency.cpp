/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Latency.cpp
*/

#include "components/Latency.hpp"

namespace rtype::components
{
    Latency::Latency(uint16_t latency) :
        _latency(latency)
    {
    }

    auto Latency::getLatency() const -> uint16_t
    {
        return this->_latency;
    }

    auto Latency::setLatency(uint16_t latency) -> void
    {
        this->_latency = latency;
    }
}
