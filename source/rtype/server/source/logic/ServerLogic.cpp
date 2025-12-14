/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerLogic
*/

#include "logic/ServerLogic.hpp"

namespace server::logic
{
    auto onConnect(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::ConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        server::protocol::handleSendAckConnect(handler, {rtype::events::EventOrigin::NETWORK, event.getSender()});
        engine.getEngine()->publish<rtype::events::SpawnEvent>({rtype::events::EventOrigin::LOCAL, 1, 1, 100.0F, 100.0F});
        // TODO: enlever le network id (1) fix et donner un vrai ID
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
        // static std::atomic<int> nextNetworkId{1};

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
            rtype::logic::onInput(engine, event);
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
