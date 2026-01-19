/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EngineBinder
*/

#pragma once

#include "logger/Logger.hpp"

#include "components/Layer.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Scroll.hpp"
#include "components/Text.hpp"
#include "components/Viewport.hpp"

#include "systems/ScrollSystem.hpp"

#include "managers/ComponentFactory.hpp"
#include "managers/SystemFactory.hpp"

namespace engine::managers
{
    /**
     * @brief Bind Engine components to the factory
     *
     * @param factory The component factory
     */
    auto bindEngineComponents(engine::managers::ComponentFactory &factory) -> void;

    /**
     * @brief Bind Engine systems to the factory
     *
     * @param factory The system factory
     */
    auto bindEngineSystems(engine::managers::SystemFactory &factory) -> void;
}
