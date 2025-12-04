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
        this->_factories[rtype::enums::EntityType::PLAYER] = [](game::managers::EntityBuilder &builder) -> void {
            builder.with<rtype::components::Position>(0, 0).with<rtype::components::Velocity>(0, 0);
        };
    }

    auto ServerEntityFactory::create(engine::ecs::Registry &r, rtype::enums::EntityType type) -> game::managers::EntityBuilder
    {
        auto e = r.spawnEntity();

        game::managers::EntityBuilder builder(r, e);

        auto it = this->_factories.find(type);

        if (it != this->_factories.end()) {
            it->second(builder);
        } else {
            engine::logger::Logger::warn("Unknown EntityType requested in Factory");
        }

        return builder;
    }
}
