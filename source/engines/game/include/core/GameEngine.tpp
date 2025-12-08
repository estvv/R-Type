/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#include "core/GameEngine.hpp"

namespace game::core
{
    template <typename... Comps, typename Func>
    auto GameEngine::addSystem(Func &&system) -> void
    {
        this->_engine->addSystem<Comps...>(std::forward<Func>(system));
    }
}
