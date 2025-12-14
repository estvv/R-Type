/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientLogic
*/

#include "logic/ClientLogic.hpp"

namespace client::logic
{
    auto onConnect(const std::shared_ptr<Handler> &handler, const rtype::events::ConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendConnect(handler, event);
    }

    auto onDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::DisconnectEvent &event, const std::function<void()> &closeCallback) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::LOCAL) {
            client::protocol::handleSendDisconnect(handler, event, closeCallback);
        } else {
            closeCallback();
        }

        rtype::logic::displayEvent(event);
    }

    auto onAckConnect(const rtype::events::AckConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onPing(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::PingEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::NETWORK) {
            engine.getEngine()->publish<rtype::events::PongEvent>({rtype::events::EventOrigin::LOCAL, event.getSender(), event.getMS()});
        } else {
            client::protocol::handleSendPing(handler, event);
        }
    }

    auto onPong(const std::shared_ptr<Handler> &handler, const rtype::events::PongEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::events::EventOrigin::LOCAL) {
            client::protocol::handleSendPong(handler, event);
        }
    }

    auto onSpawnEntity(game::core::GameEngine &engine, const rtype::events::SpawnEvent &event, int myNetworkID) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onSpawnEntity(engine, event);

        if (event.getNetworkId() != myNetworkID) {
            try {
                auto &registry = engine.getEngine()->getRegistry();
                auto entity = rtype::logic::findEntityByNetworkID(registry, event.getNetworkId());

                registry.removeComponent<rtype::components::Controllable>(entity);

                engine::logger::Logger::debug("Removed control on: " + std::to_string(event.getNetworkId()));

            } catch (const std::exception &e) {
                engine::logger::Logger::warn("failed to remove component: " + std::string(e.what()));
            }
        }
    }

    auto onKillEntity(game::core::GameEngine &engine, const rtype::events::KillEntityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onKillEntity(engine, event);
    }

    auto onMoveEntity(game::core::GameEngine &engine, const rtype::events::MoveEntityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onMoveEntity(engine, event);
    }

    auto onInput(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::InputEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendInput(handler, event);

        if (event.getAction() != rtype::enums::GameAction::SHOOT) {
            rtype::logic::onMoveInput(engine, event);
        }
    }

    auto onCollision(game::core::GameEngine &engine, const rtype::events::CollisionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onCollision(engine, event);
    }
}
