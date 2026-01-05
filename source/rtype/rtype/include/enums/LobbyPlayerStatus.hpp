/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyPlayerStatus
*/

#pragma once

#include <cstdint>
#include <ostream>

namespace rtype::enums
{
    enum class LobbyPlayerStatus : uint8_t
    {
        NOT_READY = 0,
        READY = 1,
        IN_GAME = 2,
        LEFT = 3,
        SPECTATING = 4,
        FINISHED_GAME = 5
    };

    /**
     * @brief Overload the output stream operator for LobbyPlayerStatus
     *
     * @param os The output stream
     * @param status The LobbyPlayerStatus to output
     * @return The output stream
     */
    inline auto operator<<(std::ostream &os, const LobbyPlayerStatus status) -> std::ostream &
    {
        switch (status) {
            case LobbyPlayerStatus::NOT_READY:
                os << "NOT_READY";
                break;
            case LobbyPlayerStatus::READY:
                os << "READY";
                break;
            case LobbyPlayerStatus::IN_GAME:
                os << "IN_GAME";
                break;
            case LobbyPlayerStatus::LEFT:
                os << "LEFT";
                break;
            case LobbyPlayerStatus::SPECTATING:
                os << "SPECTATING";
                break;
            case LobbyPlayerStatus::FINISHED_GAME:
                os << "FINISHED_GAME";
                break;
            default:
                os << "UNKNOWN_STATUS";
                break;
        }
        return os;
    }
}
