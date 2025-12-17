/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Binder
*/

#include "managers/ServerBinder.hpp"

namespace server::managers
{
    auto bindServerComponents(engine::managers::ComponentFactory &factory) -> void
    {
        rtype::managers::bindRTypeComponents(factory);
    }
}
