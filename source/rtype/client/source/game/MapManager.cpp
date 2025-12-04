/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MapManager
*/

#include "game/MapManager.hpp"
#include "managers/EntityFactory.hpp"

namespace client::game
{
    auto MapManager::spawnEntitiesFromMap(engine::ecs::Registry &registry, const std::vector<game::MapEntities> &entity) -> void
    {
        ::game::managers::EntityFactory f;

        for (const auto &entities : entity) {
            switch (entities.type) {
                case game::EntityType::PLAYER:
                    f.createPlayer(registry, entities.x, entities.y);
                    break;
                case game::EntityType::ENEMY:
                    f.createWall(registry, entities.x, entities.y);
                    break;
                default:
                    break;
            }
        }
    }
}
