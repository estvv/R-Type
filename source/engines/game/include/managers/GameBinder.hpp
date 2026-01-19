/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameBinder
*/

#pragma once

#include "logger/Logger.hpp"

#include "managers/EngineBinder.hpp"

#include "components/NetworkID.hpp"
#include "components/Velocity.hpp"

#include "managers/ComponentFactory.hpp"
#include "managers/SystemFactory.hpp"

namespace game::managers
{
    /**
     * @brief Bind Game components to the factory
     *
     * @param factory The component factory
     */
    auto bindGameComponents(engine::managers::ComponentFactory &factory) -> void;

    /**
     * @brief Bind Game systems to the factory
     *
     * @param factory The system factory
     */
    auto bindGameSystems(engine::managers::SystemFactory &factory) -> void;
}
