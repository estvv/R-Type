/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerBinder
*/

#pragma once

#include "logger/Logger.hpp"

#include "managers/RTypeBinder.hpp"

#include "components/AIPattern.hpp"
#include "components/NetworkID.hpp"
#include "components/State.hpp"

#include "systems/AISystem.hpp"
#include "systems/CleanupSystem.hpp"
#include "systems/MetadataSystem.hpp"
#include "systems/PlayerBoundarySystem.hpp"
#include "systems/WaveSystem.hpp"
#include "systems/WeaponSystem.hpp"

#include "managers/ComponentFactory.hpp"
#include "managers/SystemFactory.hpp"

namespace server::managers
{
    /**
     * @brief Bind server components
     *
     * @param factory The component factory
     */
    auto bindServerComponents(engine::managers::ComponentFactory &factory) -> void;

    /**
     * @brief Bind server systems
     *
     * @param factory The system factory
     */
    auto bindServerSystems(engine::managers::SystemFactory &factory) -> void;
}
