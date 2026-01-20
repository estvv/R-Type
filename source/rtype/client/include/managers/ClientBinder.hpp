/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Binder
*/

#pragma once

#include "logger/Logger.hpp"

#include "library/IInput.hpp"
#include "library/IRender.hpp"

#include "managers/EventManager.hpp"
#include "managers/GraphicBinder.hpp"
#include "managers/RTypeBinder.hpp"

#include "components/Camera.hpp"
#include "components/Clickable.hpp"
#include "components/PlayerStats.hpp"
#include "components/Text.hpp"

#include "systems/HitboxRenderingSystem.hpp"
#include "systems/TextInputSystem.hpp"
#include "systems/game/GameInteractionSystem.hpp"
#include "systems/game/HUDRenderingSystem.hpp"
#include "systems/game/ScoreboardRenderingSystem.hpp"
#include "systems/menu/MenuInteractionSystem.hpp"

#include "managers/ComponentFactory.hpp"
#include "managers/SystemFactory.hpp"

#include "utils/Keybinds.hpp"

namespace client::managers
{
    /**
     * @brief Bind client components to the factory
     *
     * @param factory The component factory
     */
    auto bindClientComponents(engine::managers::ComponentFactory &factory) -> void;

    /**
     * @brief Bind client systems to the factory
     *
     * @param factory The system factory
     * @param graphics The graphics library
     * @param input The input library
     */
    auto bindClientSystems(engine::managers::SystemFactory &factory, const std::shared_ptr<graphic::library::IRender> &graphics, const std::shared_ptr<graphic::library::IInput> &input,
                           const engine::config::JsonObject &clientConfig) -> void;
}
