/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerLogic
*/

#include "logic/ServerLogic.hpp"

namespace server::logic
{
    static auto getNextNetworkId(void) -> int
    {
        static std::atomic<int> nextNetworkId{1};

        return nextNetworkId++;
    }

    auto onConnect(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::ConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        server::protocol::handleSendAckConnect(handler, {rtype::events::EventOrigin::NETWORK, event.getSender()});
        engine.getEngine()->publish<rtype::events::SpawnEvent>({rtype::events::EventOrigin::LOCAL, getNextNetworkId(), engine.getTemplateId("PLAYER"), 100.0F, 100.0F});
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
                std::string projectileName = weapon.getProjectileTemplate();
                int templateId = engine.getTemplateId(projectileName);
                int bulletNetId = getNextNetworkId();
                auto bulletEntity = engine.spawnEntity(projectileName);

                auto &bulletPos = registry.getComponents<rtype::components::Position>();
                float spawnX = pos.getX() + 10.0F;
                float spawnY = pos.getY();

                if (bulletEntity < bulletPos.size() && bulletPos[bulletEntity]) {
                    bulletPos[bulletEntity]->setX(spawnX);
                    bulletPos[bulletEntity]->setY(spawnY);
                }

                registry.addComponent(bulletEntity, game::components::NetworkID(bulletNetId));

                engine.getEngine()->publish<rtype::events::SpawnEvent>({rtype::events::EventOrigin::LOCAL, bulletNetId, templateId, spawnX, spawnY});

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

    auto onDeath(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::DeathEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        (void)engine;
        if (event.getOrigin() == rtype::events::EventOrigin::LOCAL) {
            server::protocol::handleSendDeath(handler, event);
        }
    }
}
