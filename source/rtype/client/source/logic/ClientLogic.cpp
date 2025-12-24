/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientLogic
*/

#include "logic/ClientLogic.hpp"

namespace client::logic
{
    auto onNetworkConnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendNetworkConnect(handler, event);
        }
    }

    auto onNetworkConnectAck(const std::shared_ptr<Handler> &, const rtype::events::NetworkConnectAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onNetworkDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkDisconnectEvent &event, const std::function<void()> &closeCallback) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendNetworkDisconnect(handler, event, closeCallback);
        } else {
            closeCallback();
        }

        rtype::logic::displayEvent(event);
    }

    auto onNetworkPing(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPingEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine.getEngine()->publish<rtype::events::NetworkPongEvent>({rtype::enums::EventOrigin::LOCAL, event.getSender(), event.getValue()});
        } else {
            client::protocol::handleSendNetworkPing(handler, event);
        }
    }

    auto onNetworkPong(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPongEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendNetworkPong(handler, event);
        }
    }

    auto onLobbyFetch(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyFetchEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyFetch(handler, event);
        }
    }

    auto onLobbyAvailable(const rtype::events::LobbyAvailableEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            // TODO Handle lobby available event (e.g., update UI)
        }
    }

    auto onLobbyCreate(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyCreate(handler, event);
        }
    }

    auto onLobbyCreateAck(const std::shared_ptr<Handler> &, const rtype::events::LobbyCreateAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onLobbyDelete(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyDeleteEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyDelete(handler, event);
        }
    }

    auto onLobbyJoin(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendLobbyJoin(handler, event);
    }

    auto onLobbyJoinAck(const std::shared_ptr<Handler> &, const rtype::events::LobbyJoinAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onLobbyLeave(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyLeaveEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendLobbyLeave(handler, event);
    }

    auto onLobbyPlayerJoined(const std::shared_ptr<Handler> &, const rtype::events::LobbyPlayerJoinedEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onLobbyPlayerLeft(const std::shared_ptr<Handler> &, const rtype::events::LobbyPlayerLeftEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onLobbyReady(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyReadyEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendLobbyReady(handler, event);
    }

    auto onLobbyMessage(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyMessageEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendLobbyMessage(handler, event);
    }

    auto onGameStart(const std::shared_ptr<Handler> &, const rtype::events::GameStartEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onGameUpdateMetadata(const std::shared_ptr<Handler> &, const rtype::events::GameUpdateMetadataEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onGameClientAction(game::core::GameEngine &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameClientActionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendGameClientAction(handler, event);

        if (event.getAction() != rtype::enums::GameAction::SHOOT) {
            rtype::logic::onGameClientAction(engine, event);
        }
    }

    auto onGameFinished(const std::shared_ptr<Handler> &, const rtype::events::GameFinishedEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onEntitySpawn(game::core::GameEngine &engine, const rtype::events::EntitySpawnEvent &event, uint32_t myNetworkID) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntitySpawn(engine, event);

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

    auto onEntityKill(game::core::GameEngine &engine, const rtype::events::EntityKillEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityKill(engine, event);
    }

    auto onEntityMove(game::core::GameEngine &engine, const rtype::events::EntityMoveEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityMove(engine, event);
    }

    auto onEntityCollision(game::core::GameEngine &engine, const rtype::events::EntityCollisionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityCollision(engine, event);
    }
}
