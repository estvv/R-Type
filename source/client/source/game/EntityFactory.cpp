/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** EntityFactory
*/

#include "game/EntityFactory.hpp"
#include "components/Collider.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"

namespace game
{
    EntityFactory::EntityFactory()
    {
    }

    auto EntityFactory::createPlayer(ecs::Registry &r, float x, float y) -> void
    {
        auto player = r.spawnEntity();
        r.emplaceComponent<components::Position>(player, x, y);
        r.emplaceComponent<components::Collider>(player, 64.0F, 64.0F);
        r.emplaceComponent<components::Velocity>(player, 0.0F, 0.0F);
    }

    auto EntityFactory::createWall(ecs::Registry &r, float x, float y) -> void
    {
        auto wall = r.spawnEntity();
        r.emplaceComponent<components::Position>(wall, x, y);
        r.emplaceComponent<components::Collider>(wall, 64.0F, 64.0F);
        r.emplaceComponent<components::Velocity>(wall, 0.0F, 0.0F);
    }

    auto EntityFactory::createStageObstacle(ecs::Registry &r, float x, float y) -> void
    {
        auto obstacle = r.spawnEntity();
        r.emplaceComponent<components::Position>(obstacle, x, y);
        r.emplaceComponent<components::Collider>(obstacle, 64.0F, 64.0F);
        r.emplaceComponent<components::Velocity>(obstacle, -20.0F, 0.0F);
    }

    auto EntityFactory::createDestroyableTile(ecs::Registry &r, float x, float y) -> void
    {
        auto tile = r.spawnEntity();
        r.emplaceComponent<components::Position>(tile, x, y);
        r.emplaceComponent<components::Collider>(tile, 64.0F, 64.0F);
        r.emplaceComponent<components::Velocity>(tile, -10.0F, 0.0F);
    }
}
