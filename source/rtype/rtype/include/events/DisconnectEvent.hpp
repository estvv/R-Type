/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DisconnectEvent
*/

#pragma once

#include "network/Endpoint.hpp"

namespace rtype::events
{
    class DisconnectEvent
    {
        public:
            DisconnectEvent(const game::network::Endpoint &sender);
            ~DisconnectEvent() = default;

            auto getSender(void) const -> game::network::Endpoint;

        private:
            game::network::Endpoint _sender;
    };
}
