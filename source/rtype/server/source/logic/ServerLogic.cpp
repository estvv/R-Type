/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerLogic
*/

#include "logic/ServerLogic.hpp"

namespace server::logic
{
    auto getNextNetworkId(void) -> uint32_t
    {
        static std::atomic<uint32_t> nextNetworkId{1};

        return nextNetworkId++;
    }

    auto onConnect(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::ConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        uint32_t networkId = getNextNetworkId();

        server::protocol::handleSendAckConnect(handler, {rtype::enums::EventOrigin::NETWORK, networkId});

        // auto &registry = engine.getEngine()->getRegistry();
        // auto &netIds = registry.getComponents<game::components::NetworkID>();
        // auto &positions = registry.getComponents<rtype::components::Position>();
        // auto &types = registry.getComponents<rtype::components::Type>();
        // auto &velocities = registry.getComponents<rtype::components::Velocity>();

        // for (auto &&[i, netId, pos, type] : engine::ecs::Zipper(netIds, positions, types)) {
        //     rtype::events::SpawnEntityEvent spawnCtx(rtype::enums::EventOrigin::LOCAL, netId.getID(), type.getType(), pos.getX(), pos.getY());
        //     game::network::NetworkData data = rtype::network::packSpawnEntityEvent(spawnCtx);
        //     engine::logger::Logger::debug("");

        // handler->sendTo(data.getPacket(), event.getSender());

        //     auto &vel = velocities[i].value();
        //     rtype::events::MoveEntityEvent moveEvt(rtype::enums::EventOrigin::LOCAL, netId.getID(), pos vel.getVx(), vel.getVy());
        //     game::network::NetworkData moveData = rtype::network::packMoveEntityEvent(moveEvt);

        //     handler->sendTo(moveData.getPacket(), event.getSender());
        // }

        engine.getEngine()->publish<rtype::events::SpawnEntityEvent>({rtype::enums::EventOrigin::LOCAL, networkId, engine.getTemplateId("PLAYER"), 100, 100});
    }

    auto onDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::DisconnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendDisconnect(handler, event);
        }
        handler->removeClient(event.getSender());
    }

    auto onPing(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::PingEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine.getEngine()->publish<rtype::events::PongEvent>({rtype::enums::EventOrigin::LOCAL, event.getSender(), event.getValue()});
        } else {
            server::protocol::handleSendPing(handler, event);
        }
    }

    auto onPong(const std::shared_ptr<Handler> &handler, const rtype::events::PongEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendPong(handler, event);
        }
    }


    auto onClientAction(game::core::GameEngine &engine, const rtype::events::ClientActionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            rtype::logic::onMoveInput(engine, event);
            // if (event.getAction() == rtype::enums::GameAction::SHOOT) {
            //     server::logic::onShootInput(engine, event);
            // } else {
            // }
        }
    }

    auto onSpawnEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::SpawnEntityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendSpawnEntity(handler, event);
            rtype::logic::onSpawnEntity(engine, event);
        }
    }

    auto onKillEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &server, const rtype::events::KillEntityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendKillEntity(server, event);
            rtype::logic::onKillEntity(engine, event);
        }
    }

    auto onMoveEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::MoveEntityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendMoveEntity(handler, event);
            rtype::logic::onMoveEntity(engine, event);
        }
    }

    // auto onShootInput(game::core::GameEngine &engine, const rtype::events::InputEvent &event) -> void
    // {
    //     auto &registry = engine.getEngine()->getRegistry();
    //     auto &positions = registry.getComponents<rtype::components::Position>();
    //     auto &netIds = registry.getComponents<game::components::NetworkID>();
    //     auto &weapons = registry.getComponents<rtype::components::Weapon>();

    //     for (auto &&[i, pos, netId, weapon] : engine::ecs::Zipper(positions, netIds, weapons)) {
    //         if (netId.getID() == event.getNetworkId()) {
    //             float playerX = pos.getX();
    //             float playerY = pos.getY();
    //             std::string projectileName = weapon.getProjectileRef();

    //             float spawnX = playerX + 10.0F;
    //             float spawnY = playerY;

    //             engine.getEngine()->publish<rtype::events::SpawnEntityEvent>({rtype::enums::EventOrigin::LOCAL, getNextNetworkId(), engine.getTemplateId(projectileName), spawnX, spawnY});

    //             engine::logger::Logger::info("Player " + std::to_string(netId.getID()) + " fired " + projectileName);
    //             break;
    //         }
    //     }
    // }

    auto onCollisionEntity(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::CollisionEntityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendCollisionEntity(handler, event);
            rtype::logic::onCollisionEntity(engine, event);
        }
    }

    // auto onDamage(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::CollisionEvent &event) -> void
    // {
    //     rtype::logic::displayEvent(event);

    //     (void)handler;
    //     (void)engine;
    //     rtype::logic::onDamage(engine, event);
    // }

    // auto onEnemyShoot(game::core::GameEngine &engine, const rtype::events::EnemyShootEvent &event) -> void
    // {
    //     auto &registry = engine.getEngine()->getRegistry();
    //     auto shooterEntity = rtype::logic::findEntityByNetworkID(registry, event.getShooterNetworkId());

    //     auto &positions = registry.getComponents<rtype::components::Position>();
    //     auto &weapons = registry.getComponents<rtype::components::Weapon>();

    //     if (shooterEntity < positions.size() && positions[shooterEntity] && shooterEntity < weapons.size() && weapons[shooterEntity]) {
    //         float spawnX = positions[shooterEntity]->getX() - 30.0F;
    //         float spawnY = positions[shooterEntity]->getY();
    //         std::string projectileName = weapons[shooterEntity]->getProjectileRef();

    //         engine.getEngine()->publish<rtype::events::SpawnEvent>({rtype::enums::EventOrigin::LOCAL, getNextNetworkId(), engine.getTemplateId(projectileName), spawnX, spawnY});

    //         engine::logger::Logger::debug("Enemy " + std::to_string(event.getShooterNetworkId()) + " fired " + projectileName);
    //     }
    // }
}
