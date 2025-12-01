/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** MapManager
*/

#include "game/MapManager.hpp"
#include "game/EntityFactory.hpp"

namespace game
{
    MapManager::MapManager()
    {
    }

    auto MapManager::spawnEntitiesFromMap(ecs::Registry &registry, const std::vector<game::MapEntities> &entity) -> void
    {
        game::EntityFactory f;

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
