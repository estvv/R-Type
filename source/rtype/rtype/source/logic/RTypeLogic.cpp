/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeLogic.cpp
*/

#include "logic/RTypeLogic.hpp"

namespace rtype::logic
{
    auto findEntityByNetworkID(engine::ecs::Registry &registry, uint32_t targetNetID) -> engine::ecs::Entity
    {
        auto &netIds = registry.getComponents<game::components::NetworkID>();

        for (std::size_t i = 0; i < netIds.size(); i++) {
            if (netIds[i] && netIds[i]->getID() == targetNetID) {
                return engine::ecs::Entity(i);
            }
        }
        throw std::runtime_error("Entity not found for NetworkID: " + std::to_string(targetNetID));
    }

    auto onMoveClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameClientActionEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto &positions = registry.getComponents<engine::components::Position>();
            auto &velocities = registry.getComponents<game::components::Velocity>();
            auto &netIds = registry.getComponents<game::components::NetworkID>();
            auto &controllables = registry.getComponents<rtype::components::Controllable>();

            for (auto &&[_, pos, vel, netId, ctrl] : engine::ecs::Zipper(positions, velocities, netIds, controllables)) {
                if (netId.getID() == event.getNetworkId()) {

                    float speed = ctrl.getSpeed();
                    int8_t targetVx = vel.getVx();
                    int8_t targetVy = vel.getVy();

                    switch (event.getAction()) {
                        case rtype::enums::GameAction::MOVE_UP:
                            targetVy = static_cast<int8_t>(-speed);
                            break;
                        case rtype::enums::GameAction::MOVE_DOWN:
                            targetVy = static_cast<int8_t>(speed);
                            break;
                        case rtype::enums::GameAction::MOVE_LEFT:
                            targetVx = static_cast<int8_t>(-speed);
                            break;
                        case rtype::enums::GameAction::MOVE_RIGHT:
                            targetVx = static_cast<int8_t>(speed);
                            break;
                        case rtype::enums::GameAction::IDLE:
                            targetVx = 0;
                            targetVy = 0;
                            break;
                        default:
                            break;
                    }

                    if (targetVx != vel.getVx() || targetVy != vel.getVy()) {
                        engine->getEngine()->publish(rtype::events::EntityMoveEvent(rtype::enums::EventOrigin::LOCAL, event.getNetworkId(), pos.getX(), pos.getY(), targetVx, targetVy));
                    }
                    break;
                }
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error: " + std::string(e.what()));
        }
    }

    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, rtype::events::EntitySpawnEvent event) -> void
    {
        try {
            std::string templateName = engine->getTemplateName(event.getRef());

            auto entity = engine->spawnEntity(templateName);

            auto &registry = engine->getEngine()->getRegistry();

            registry.addComponent(entity, game::components::NetworkID(event.getNetworkId()));
            registry.addComponent(entity, rtype::components::Type(event.getRef()));

            auto &posArray = registry.getComponents<engine::components::Position>();

            if (posArray.size() > static_cast<std::size_t>(entity) && posArray[entity]) {
                posArray[entity]->setX(event.getPosition().getX());
                posArray[entity]->setY(event.getPosition().getY());
            }

            auto &velArray = registry.getComponents<game::components::Velocity>();

            if (velArray.size() > static_cast<std::size_t>(entity) && velArray[entity]) {
                velArray[entity]->setVx(event.getVelocity().getX());
                velArray[entity]->setVy(event.getVelocity().getY());
            }

            engine::logger::Logger::debug("Logic: Spawn " + templateName + " (ID: " + std::to_string(event.getRef()) + ")");

        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error: " + std::string(e.what()));
        }
    }

    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityKillEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = findEntityByNetworkID(registry, event.getNetworkId());

            engine->killEntity(entity);

            engine::logger::Logger::debug("Logic: Kill entity with NetworkID: " + std::to_string(event.getNetworkId()));
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error: " + std::string(e.what()));
        }
    }

    auto onEntityMove(const std::shared_ptr<game::core::GameEngine> &engine, rtype::events::EntityMoveEvent event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();

            auto &velocities = registry.getComponents<game::components::Velocity>();
            auto &positions = registry.getComponents<engine::components::Position>();
            auto &netIds = registry.getComponents<game::components::NetworkID>();

            for (auto &&[_, vel, pos, netId] : engine::ecs::Zipper(velocities, positions, netIds)) {
                if (netId.getID() == event.getNetworkId()) {
                    vel.setVx(event.getVelocity().getX());
                    vel.setVy(event.getVelocity().getY());

                    // server envoie à client et donc il doit mettre à jour pos direct
                    if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
                        pos.setPosition(event.getPosition());
                    }
                    break;
                }
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error: " + std::string(e.what()));
        }
    }

    // static auto applyDamageLogic(const std::shared_ptr<game::core::GameEngine> &engine, engine::ecs::Registry &registry, engine::ecs::Entity victim, engine::ecs::Entity attacker) -> void
    // {
    //     auto &lifes = registry.getComponents<rtype::components::Life>();
    //     auto &damages = registry.getComponents<rtype::components::Damage>();

    //     if (victim >= lifes.size() || !lifes[victim].has_value()) {
    //         return;
    //     }

    //     auto &life = lifes[victim].value();

    //     if (life.getIsDead() || life.getInvincibleTime() > 0.0F) {
    //         return;
    //     }

    //     int damageAmount = 50;

    //     if (attacker < damages.size() && damages[attacker].has_value()) {
    //         damageAmount = damages[attacker]->getDamageAmount();
    //     }

    //     life.setHealth(life.getHealth() - static_cast<float>(damageAmount));
    //     engine::logger::Logger::debug("Logic: Entity " + std::to_string(victim) + " HP: " + std::to_string(life.getHealth()));

    //     if (life.getHealth() <= 0.0F) {
    //         life.setHealth(0.0F);
    //         life.setIsDead(true);

    //         auto &netIds = registry.getComponents<game::components::NetworkID>();
    //         int netId = -1;

    //         if (victim < netIds.size() && netIds[victim].has_value()) {
    //             netId = netIds[victim]->getID();
    //         }

    //         engine->getEngine()->publish(rtype::events::KillEntityEvent(rtype::enums::EventOrigin::LOCAL, netId));
    //         registry.killEntity(victim);
    //     }
    // }

    // static auto handlePlayerEnemy(const std::shared_ptr<game::core::GameEngine> &engine, engine::ecs::Registry &r, engine::ecs::Entity entityA, HITBOX_TYPE typeA, engine::ecs::Entity entityB,
    // HITBOX_TYPE typeB) -> bool
    // {
    //     auto &netIds = r.getComponents<game::components::NetworkID>();

    //     if (typeA == HITBOX_TYPE::PLAYER && typeB == HITBOX_TYPE::ENEMY) {
    //         if (entityA < netIds.size() && netIds[entityA]) {
    //             engine->getEngine()->publish(rtype::events::KillEntityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityA]->getID()));
    //         }
    //         r.killEntity(entityA);
    //         return true;
    //     }
    //     if (typeA == HITBOX_TYPE::ENEMY && typeB == HITBOX_TYPE::PLAYER) {
    //         if (entityB < netIds.size() && netIds[entityB]) {
    //             engine->getEngine()->publish(rtype::events::KillEntityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityB]->getID()));
    //         }
    //         r.killEntity(entityB);
    //         return true;
    //     }
    //     return false;
    // }

    // static auto handleBulletEnemy(const std::shared_ptr<game::core::GameEngine> &engine, engine::ecs::Registry &r, engine::ecs::Entity entityA, HITBOX_TYPE typeA, engine::ecs::Entity entityB,
    // HITBOX_TYPE typeB) -> bool
    // {
    //     auto &netIds = r.getComponents<game::components::NetworkID>();

    //     if (typeA == HITBOX_TYPE::BULLET && typeB == HITBOX_TYPE::ENEMY) {
    //         applyDamageLogic(engine, r, entityB, entityA);
    //         if (entityA < netIds.size() && netIds[entityA]) {
    //             engine->getEngine()->publish(rtype::events::KillEntityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityA]->getID()));
    //         }
    //         r.killEntity(entityA);
    //         return true;
    //     }
    //     if (typeA == HITBOX_TYPE::ENEMY && typeB == HITBOX_TYPE::BULLET) {
    //         applyDamageLogic(engine, r, entityA, entityB);
    //         if (entityB < netIds.size() && netIds[entityB]) {
    //             engine->getEngine()->publish(rtype::events::KillEntityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityB]->getID()));
    //         }
    //         r.killEntity(entityB);
    //         return true;
    //     }
    //     return false;
    // }

    // static auto handlePlayerWall(const std::shared_ptr<game::core::GameEngine> &engine, engine::ecs::Registry &r, engine::ecs::Entity entityA, HITBOX_TYPE typeA, engine::ecs::Entity entityB,
    // HITBOX_TYPE typeB) -> bool
    // {
    //     auto &lifes = r.getComponents<rtype::components::Life>();
    //     auto checkWallDeath = [&](engine::ecs::Entity player) -> void {
    //         if (player >= lifes.size() || !lifes[player].has_value()) {
    //             return;
    //         }

    //         auto &life = lifes[player].value();

    //         if (!life.getIsDead() && life.getInvincibleTime() <= 0.0F) {
    //             life.setHealth(0.0F);
    //             life.setIsDead(true);

    //             auto &netIds = r.getComponents<game::components::NetworkID>();
    //             int netId = (player < netIds.size() && netIds[player].has_value()) ? netIds[player]->getID() : -1;

    //             engine->getEngine()->publish(rtype::events::KillEntityEvent(rtype::enums::EventOrigin::LOCAL, netId));
    //             r.killEntity(player);
    //         }
    //     };

    //     if (typeA == HITBOX_TYPE::PLAYER && typeB == HITBOX_TYPE::WALL) {
    //         checkWallDeath(entityA);
    //         return true;
    //     }
    //     if (typeA == HITBOX_TYPE::WALL && typeB == HITBOX_TYPE::PLAYER) {
    //         checkWallDeath(entityB);
    //         return true;
    //     }
    //     return false;
    // }

    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityCollisionEvent &event) -> void
    {
        engine::ecs::Entity entityA{0};
        engine::ecs::Entity entityB{0};
        auto &registry = engine->getEngine()->getRegistry();

        try {
            entityA = findEntityByNetworkID(registry, event.getNetworkIdA());
            entityB = findEntityByNetworkID(registry, event.getNetworkIdB());
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error in Collision Handling: " + std::string(e.what()));
            return;
        }

        try {
            auto &colliders = registry.getComponents<rtype::components::Collider>();

            if (entityA < colliders.size() && colliders[entityA] && entityB < colliders.size() && colliders[entityB]) {

                HITBOX_TYPE typeA = colliders[entityA]->getType();
                HITBOX_TYPE typeB = colliders[entityB]->getType();

                if ((typeA == HITBOX_TYPE::PLAYER && typeB == HITBOX_TYPE::BULLET) || (typeA == HITBOX_TYPE::BULLET && typeB == HITBOX_TYPE::PLAYER)) {
                    return;
                }
            }

            auto &velocities = registry.getComponents<game::components::Velocity>();
            auto &positions = registry.getComponents<engine::components::Position>();

            auto applyPhysics = [&](engine::ecs::Entity e) -> void {
                if (!registry.isValidEntity(e)) {
                    return;
                }

                if (e >= velocities.size() || !velocities[e].has_value()) {
                    return;
                }

                auto &vel = velocities[e].value();

                if (e < positions.size() && positions[e].has_value()) {
                    auto &pos = positions[e].value();
                    pos.setX(pos.getX() - static_cast<uint16_t>(vel.getVx()));
                    pos.setY(pos.getY() - static_cast<uint16_t>(vel.getVy()));
                }
                vel.setVx(0.0F);
                vel.setVy(0.0F);
            };

            applyPhysics(entityA);
            applyPhysics(entityB);

            // onDamage(engine, event);

        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error in Collisions: " + std::string(e.what()));
        }
    }

    // auto onDamage(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::CollisionEvent &event) -> void
    // {
    //     auto &registry = engine->getEngine()->getRegistry();
    //     engine::ecs::Entity entityA{0};
    //     engine::ecs::Entity entityB{0};

    //     try {
    //         entityA = findEntityByNetworkID(registry, event.getNetworkIdA());
    //         entityB = findEntityByNetworkID(registry, event.getNetworkIdB());
    //     } catch (const std::exception &e) {
    //         engine::logger::Logger::error("Logic Error in Damage Handling: " + std::string(e.what()));
    //         return;
    //     }

    //     auto &colliders = registry.getComponents<rtype::components::Collider>();

    //     if (!colliders[entityA].has_value() || !colliders[entityB].has_value()) {
    //         return;
    //     }

    //     HITBOX_TYPE typeA = colliders[entityA]->getType();
    //     HITBOX_TYPE typeB = colliders[entityB]->getType();

    //     if (typeA == HITBOX_TYPE::ALLY && typeB == HITBOX_TYPE::ALLY) {
    //         return;
    //     }

    //     if (handlePlayerEnemy(engine, registry, entityA, typeA, entityB, typeB)) {
    //         return;
    //     }

    //     if (handleBulletEnemy(engine, registry, entityA, typeA, entityB, typeB)) {
    //         return;
    //     }

    //     if (handlePlayerWall(engine, registry, entityA, typeA, entityB, typeB)) {
    //         return;
    //     }
    // }
}
