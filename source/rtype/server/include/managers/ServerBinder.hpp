/*
** EPITECH PROJECT, 2026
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
#include "network/handlers/ServerHandler.hpp"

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
     * @param handler The server handler
     */
    auto bindServerSystems(engine::managers::SystemFactory &factory, const std::shared_ptr<game::network::handlers::ServerHandler> &handler = nullptr) -> void;
}
