/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerLogic
*/

#include "logic/ServerLogic.hpp"
#include <atomic>

namespace server::logic
{
    auto getNextNetworkId(void) -> int
    {
        static std::atomic<int> nextNetworkId{1};

        return nextNetworkId++;
    }

    auto onConnect(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::ConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        int networkId = getNextNetworkId();

        server::protocol::handleSendAckConnect(handler, {rtype::events::EventOrigin::NETWORK, event.getSender(), networkId});

        auto &registry = engine.getEngine()->getRegistry();
        auto &netIds = registry.getComponents<game::components::NetworkID>();
        auto &positions = registry.getComponents<rtype::components::Position>();
        auto &types = registry.getComponents<rtype::components::Type>();
        auto &velocities = registry.getComponents<rtype::components::Velocity>();

        for (auto &&[i, netId, pos, type] : engine::ecs::Zipper(netIds, positions, types)) {
            rtype::events::SpawnEvent spawnCtx(rtype::events::EventOrigin::LOCAL, netId.getID(), type.getType(), pos.getX(), pos.getY());
            game::network::NetworkData data = rtype::events::packSpawnEvent(spawnCtx);
            engine::logger::Logger::debug("");

            handler->sendTo(data.getPacket(), event.getSender());

            if (velocities[i]) {
                auto &vel = velocities[i].value();
                rtype::events::MoveEntityEvent moveEvt(rtype::events::EventOrigin::LOCAL, netId.getID(), vel.getVx(), vel.getVy());
                game::network::NetworkData moveData = rtype::events::packMoveEntityEvent(moveEvt);

                handler->sendTo(moveData.getPacket(), event.getSender());
            }
        }

        engine.getEngine()->publish<rtype::events::SpawnEvent>({rtype::events::EventOrigin::LOCAL, networkId, engine.getTemplateId("PLAYER"), 100.0F, 100.0F});
    }

    auto onDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::DisconnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::LOCAL) {
            server::protocol::handleSendDisconnect(handler, event);
        }
        handler->removeClient(event.getSender());
    }

    auto onPing(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::PingEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::NETWORK) {
            engine.getEngine()->publish<rtype::events::PongEvent>({rtype::events::EventOrigin::LOCAL, event.getSender(), event.getMS()});
        } else {
            server::protocol::handleSendPing(handler, event);
        }
    }

    auto onPong(const std::shared_ptr<Handler> &handler, const rtype::events::PongEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::LOCAL) {
            server::protocol::handleSendPong(handler, event);
        }
    }

    auto onSpawnEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::SpawnEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::LOCAL) {
            server::protocol::handleSendSpawnEntity(handler, event);
            rtype::logic::onSpawnEntity(engine, event);
        }
    }

    auto onKillEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &server, const rtype::events::KillEntityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::LOCAL) {
            server::protocol::handleSendKillEntity(server, event);
            rtype::logic::onKillEntity(engine, event);
        }
    }

    auto onMoveEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::MoveEntityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::LOCAL) {
            server::protocol::handleSendMoveEntity(handler, event);
            rtype::logic::onMoveEntity(engine, event);
        }
    }

    auto onInput(game::core::GameEngine &engine, const rtype::events::InputEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::NETWORK) {
            if (event.getAction() == rtype::enums::GameAction::SHOOT) {
                server::logic::onShootInput(engine, event);
            } else {
                rtype::logic::onMoveInput(engine, event);
            }
        }
    }

    auto onShootInput(game::core::GameEngine &engine, const rtype::events::InputEvent &event) -> void
    {
        auto &registry = engine.getEngine()->getRegistry();
        auto &positions = registry.getComponents<rtype::components::Position>();
        auto &netIds = registry.getComponents<game::components::NetworkID>();
        auto &weapons = registry.getComponents<rtype::components::Weapon>();

        for (auto &&[i, pos, netId, weapon] : engine::ecs::Zipper(positions, netIds, weapons)) {
            if (netId.getID() == event.getNetworkId()) {
                float playerX = pos.getX();
                float playerY = pos.getY();
                std::string projectileName = weapon.getProjectileRef();

                float spawnX = playerX + 10.0F;
                float spawnY = playerY;

                engine.getEngine()->publish<rtype::events::SpawnEvent>({rtype::events::EventOrigin::LOCAL, getNextNetworkId(), engine.getTemplateId(projectileName), spawnX, spawnY});

                engine::logger::Logger::info("Player " + std::to_string(netId.getID()) + " fired " + projectileName);
                break;
            }
        }
    }

    auto onCollision(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::CollisionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::LOCAL) {
            server::protocol::handleSendCollision(handler, event);
            rtype::logic::onCollision(engine, event);
        }
    }

    auto onDamage(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::CollisionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        (void)handler;
        (void)engine;
        rtype::logic::onDamage(engine, event);
    }

    auto onEnemyShoot(game::core::GameEngine &engine, const rtype::events::EnemyShootEvent &event) -> void
    {
        auto &registry = engine.getEngine()->getRegistry();
        auto shooterEntity = rtype::logic::findEntityByNetworkID(registry, event.getShooterNetworkId());

        auto &positions = registry.getComponents<rtype::components::Position>();
        auto &weapons = registry.getComponents<rtype::components::Weapon>();

        if (shooterEntity < positions.size() && positions[shooterEntity] && shooterEntity < weapons.size() && weapons[shooterEntity]) {
            float spawnX = positions[shooterEntity]->getX() - 30.0F;
            float spawnY = positions[shooterEntity]->getY();
            std::string projectileName = weapons[shooterEntity]->getProjectileRef();

            engine.getEngine()->publish<rtype::events::SpawnEvent>({rtype::events::EventOrigin::LOCAL, getNextNetworkId(), engine.getTemplateId(projectileName), spawnX, spawnY});

            engine::logger::Logger::debug("Enemy " + std::to_string(event.getShooterNetworkId()) + " fired " + projectileName);
        }
    }
}
