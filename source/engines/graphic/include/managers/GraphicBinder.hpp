/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GraphicBinder
*/

#pragma once

#include "logger/Logger.hpp"

#include "components/Camera.hpp"
#include "components/Clickable.hpp"
#include "components/Drawable.hpp"
#include "components/Text.hpp"

#include "systems/BackgroundRenderingSystem.hpp"
#include "systems/CameraEndSystem.hpp"
#include "systems/CameraStartSystem.hpp"
#include "systems/ClearScreenSystem.hpp"
#include "systems/DrawingEndSystem.hpp"
#include "systems/DrawingStartSystem.hpp"
#include "systems/RectRenderingSystem.hpp"
#include "systems/SpriteRenderingSystem.hpp"
#include "systems/TextRenderingSystem.hpp"

#include "managers/ComponentFactory.hpp"
#include "managers/SystemFactory.hpp"

namespace graphic::managers
{
    /**
     * @brief Bind Graphic components to the factory
     *
     * @param factory The component factory
     */
    auto bindGraphicComponents(engine::managers::ComponentFactory &factory) -> void;

    /**
     * @brief Bind Graphic systems to the factory
     *
     * @param factory The system factory
     * @param graphics The graphics rendering interface
     */
    auto bindGraphicSystems(engine::managers::SystemFactory &factory, const std::shared_ptr<graphic::library::IRender> &graphics) -> void;
}
