/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#pragma once

#include "core/GameEngine.hpp"

namespace game::core
{
    template <typename... Comps, typename Func>
    auto GameEngine::addSystem(const Func &system, bool isGlobal) -> void
    {
        this->_engine->addSystem<Comps...>(system, isGlobal);
    }

    template <typename... Comps, typename Func>
    auto GameEngine::addSystem(Func &&system, bool isGlobal) -> void
    {
        this->_engine->addSystem<Comps...>(std::forward<Func>(system), isGlobal);
    }
}
