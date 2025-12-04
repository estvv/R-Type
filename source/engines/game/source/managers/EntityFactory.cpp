/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityFactory
*/

#include "managers/EntityFactory.hpp"

namespace game::managers
{
    auto EntityFactory::createPlayer(engine::ecs::Registry &r, float x, float y) -> void
    {
        auto player = r.spawnEntity();
        r.emplaceComponent<rtype::components::Position>(player, x, y);
        r.emplaceComponent<rtype::components::Collider>(player, 64.0F, 64.0F);
        r.emplaceComponent<rtype::components::Velocity>(player, 0.0F, 0.0F);
    }

    auto EntityFactory::createWall(engine::ecs::Registry &r, float x, float y) -> void
    {
        auto wall = r.spawnEntity();
        r.emplaceComponent<rtype::components::Position>(wall, x, y);
        r.emplaceComponent<rtype::components::Collider>(wall, 64.0F, 64.0F);
        r.emplaceComponent<rtype::components::Velocity>(wall, 0.0F, 0.0F);
    }

    auto EntityFactory::createStageObstacle(engine::ecs::Registry &r, float x, float y) -> void
    {
        auto obstacle = r.spawnEntity();
        r.emplaceComponent<rtype::components::Position>(obstacle, x, y);
        r.emplaceComponent<rtype::components::Collider>(obstacle, 64.0F, 64.0F);
        r.emplaceComponent<rtype::components::Velocity>(obstacle, -20.0F, 0.0F);
    }

    auto EntityFactory::createDestroyableTile(engine::ecs::Registry &r, float x, float y) -> void
    {
        auto tile = r.spawnEntity();
        r.emplaceComponent<rtype::components::Position>(tile, x, y);
        r.emplaceComponent<rtype::components::Collider>(tile, 64.0F, 64.0F);
        r.emplaceComponent<rtype::components::Velocity>(tile, -10.0F, 0.0F);
    }
}
