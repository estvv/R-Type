/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EventOrigin
*/

#pragma once

#include <cstdint>
#include <ostream>

namespace rtype::enums
{
    enum class EventOrigin : std::uint8_t
    {
        LOCAL = 0,
        NETWORK = 1
    };

    /**
     * @brief Overload the output stream operator for EventOrigin
     *
     * @param os The output stream
     * @param origin The EventOrigin to output
     * @return The output stream
     */
    inline auto operator<<(std::ostream &os, const EventOrigin origin) -> std::ostream &
    {
        switch (origin) {
            case EventOrigin::LOCAL:
                os << "LOCAL";
                break;
            case EventOrigin::NETWORK:
                os << "NETWORK";
                break;
            default:
                os << "UNKNOWN_ORIGIN";
                break;
        }
        return os;
    }
}
