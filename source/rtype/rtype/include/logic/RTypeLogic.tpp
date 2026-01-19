/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** RTypeLogic
*/

#pragma once

#include "logic/RTypeLogic.hpp"

#include "enums/EventOrigin.hpp"
#include "logger/Logger.hpp"

namespace rtype::logic
{
    template <typename EventType>
    auto displayEvent(const EventType &event) -> void
    {
        engine::logger::Logger::debug("Event Received:");
        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            engine::logger::Logger::debug(engine::logger::Logger::coloring("Local", MY_GREEN));
        } else {
            engine::logger::Logger::debug(engine::logger::Logger::coloring("Network", MY_ORANGE));
        }
        engine::logger::Logger::debug(event);
    }
}
