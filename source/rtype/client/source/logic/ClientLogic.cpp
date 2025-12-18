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

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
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

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine.getEngine()->publish<rtype::events::PongEvent>({rtype::enums::EventOrigin::LOCAL, event.getSender(), event.getValue()});
        } else {
            client::protocol::handleSendPing(handler, event);
        }
    }

    auto onPong(const std::shared_ptr<Handler> &handler, const rtype::events::PongEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendPong(handler, event);
        }
    }


    auto onClientAction(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::ClientActionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendClientActionEvent(handler, event);

        if (event.getAction() != rtype::enums::GameAction::SHOOT) {
            rtype::logic::onMoveInput(engine, event);
        }
    }

    auto onSpawnEntity(game::core::GameEngine &engine, const rtype::events::SpawnEntityEvent &event, uint32_t myNetworkID) -> void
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

    auto onCollisionEntity(game::core::GameEngine &engine, const rtype::events::CollisionEntityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onCollisionEntity(engine, event);
    }
}
