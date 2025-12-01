/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerEntityFactory
*/

#include "managers/factories/ServerEntityFactory.hpp"

namespace managers::factories
{
    ServerEntityFactory::ServerEntityFactory(void)
    {
        this->_factories[enums::EntityType::PLAYER] = [](managers::builders::EntityBuilder &builder) -> void {
            builder.with<components::Position>(0, 0).with<components::Velocity>(0, 0);
        };
    }

    auto ServerEntityFactory::create(ecs::Registry &r, enums::EntityType type) -> builders::EntityBuilder
    {
        auto e = r.spawnEntity();

        managers::builders::EntityBuilder builder(r, e);

        auto it = this->_factories.find(type);

        if (it != this->_factories.end()) {
            it->second(builder);
        } else {
            logger::Logger::warn("Unknown EntityType requested in Factory");
        }

        return builder;
    }
}
