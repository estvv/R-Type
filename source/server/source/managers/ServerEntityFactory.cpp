/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerEntityFactory
*/

#include "managers/ServerEntityFactory.hpp"

namespace server::managers
{
    ServerEntityFactory::ServerEntityFactory(void)
    {
        this->_factories[enums::EntityType::PLAYER] = [](engine::managers::EntityBuilder &builder) -> void {
            builder.with<game::components::Position>(0, 0).with<game::components::Velocity>(0, 0);
        };
    }

    auto ServerEntityFactory::create(engine::ecs::Registry &r, enums::EntityType type) -> engine::managers::EntityBuilder
    {
        auto e = r.spawnEntity();

        engine::managers::EntityBuilder builder(r, e);

        auto it = this->_factories.find(type);

        if (it != this->_factories.end()) {
            it->second(builder);
        } else {
            logger::Logger::warn("Unknown EntityType requested in Factory");
        }

        return builder;
    }
}
