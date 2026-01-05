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

    auto onNetworkDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkDisconnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendNetworkDisconnect(handler, event);
        }

        rtype::logic::displayEvent(event);
    }

    auto onNetworkPing(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPingEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine->getEngine()->publish<rtype::events::NetworkPongEvent>({rtype::enums::EventOrigin::LOCAL, event.getSender(), event.getValue()});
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

    auto onLobbyFetchAck(const rtype::events::LobbyFetchAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            // TODO Handle lobby fetch ack event (update UI)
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

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyJoin(handler, event);
        }
    }

    auto onLobbyJoinAck(const std::shared_ptr<Handler> &, const rtype::events::LobbyJoinAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onLobbyLeave(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyLeaveEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyLeave(handler, event);
        }
    }

    auto onLobbyPlayer(const std::shared_ptr<Handler> &, const rtype::events::LobbyPlayerEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onLobbyReady(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyReadyEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyReady(handler, event);
        }
    }

    auto onLobbyMessage(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyMessageEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyMessage(handler, event);
        }
        // update UI with the new message
    }

    auto onGameStart(const std::shared_ptr<Handler> &, const rtype::events::GameStartEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onGameUpdateMetadata(const std::shared_ptr<Handler> &, const rtype::events::GameUpdateMetadataEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onGameClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameClientActionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendGameClientAction(handler, event);

        if (event.getAction() != rtype::enums::GameAction::SHOOT) {
            rtype::logic::onMoveClientAction(engine, event);
        } else {
            //! là il faut juste play le son du shoot
            //! pr le son faudrait avoir 1 état = 1 son
            //! faudrait vrm le gérer de façon modulaire pour pouvoir
            //! play des sons dans les menus ou autre facilement
        }
    }

    auto onGameFinished(const std::shared_ptr<Handler> &, const rtype::events::GameFinishedEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntitySpawnEvent &event, uint32_t myNetworkID) -> void
    {
        (void)myNetworkID;
        rtype::logic::displayEvent(event);

        rtype::logic::onEntitySpawn(engine, event);
    }

    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityKillEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityKill(engine, event);

        engine->getEngine()->publish(rtype::events::GameSoundEvent(rtype::enums::EventOrigin::LOCAL, rtype::enums::SoundType::EXPLOSION));
    }

    auto onEntityMove(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityMoveEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityMove(engine, event);
    }

    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityCollisionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityCollision(engine, event);
    }

    auto onDevDirectConnect(const std::shared_ptr<Handler> &handler, const rtype::events::DevDirectConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendDevDirectConnect(handler, event);
        }
    }
}
