/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientLogic
*/

#include "logic/ClientLogic.hpp"

namespace client::logic
{
    // static uint32_t g_myPlayerNetworkId = 0;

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

    auto onLobbyData(const std::shared_ptr<Handler> &, const rtype::events::LobbyDataEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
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

    auto onGameStart(const std::shared_ptr<Handler> &, const rtype::events::GameStartEvent &event, const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void
    {
        rtype::logic::displayEvent(event);
        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine::logger::Logger::info("Game Start received. Loading Map ID: " + std::to_string(event.getMapId()));

            sceneManager->changeScene(event.getMapId(), true);
        }
    }

    auto onGameUpdateMetadata(const std::shared_ptr<Handler> &, const rtype::events::GameUpdateMetadataEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onGameUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameUpdateScrollEvent &event) -> void
    {
        auto &scrolls = engine->getEngine()->getRegistry().getComponents<engine::components::Scroll>();

        for (auto &scroll : scrolls) {
            if (scroll) {
                scroll->setSpeed(event.getSpeed());
                scroll->setOffset(event.getOffset());
            }
        }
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

    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntitySpawnEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntitySpawn(engine, event);

        // if (event.getNetworkId() != g_myPlayerNetworkId) {
        //     auto &registry = engine->getEngine()->getRegistry();
        //     auto &netIds = registry.getComponents<game::components::NetworkID>();

        //     for (std::size_t i = 0; i < netIds.size(); i++) {
        //         if (netIds[i] && netIds[i]->getID() == g_myPlayerNetworkId) {
        //             registry.removeComponent<rtype::components::Controllable>(engine::ecs::Entity(i));
        //             break;
        //         }
        //     }
        // }
    }

    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityCollisionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityCollision(engine, event);
    }

    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityKillEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityKill(engine, event);

        engine->getEngine()->publish(rtype::events::GameSoundEvent(rtype::enums::EventOrigin::LOCAL, rtype::enums::SoundType::EXPLOSION));
    }

    auto onEntityUpdatePosition(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdatePositionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = rtype::logic::findEntityByNetworkID(registry, event.getNetworkId());
            auto &positions = registry.getComponents<engine::components::Position>();
            auto &controllables = registry.getComponents<rtype::components::Controllable>();

            if (entity < positions.size() && positions[entity]) {
                int16_t newX = static_cast<int16_t>(event.getPosition().getX());
                int16_t newY = static_cast<int16_t>(event.getPosition().getY());

                if (registry.entityHasComponent<rtype::components::Controllable>(controllables, entity)) {
                    auto &scrolls = registry.getComponents<engine::components::Scroll>();
                    auto &viewports = registry.getComponents<engine::components::Viewport>();
                    auto &rectangles = registry.getComponents<engine::components::Rectangle>();
                    auto &scales = registry.getComponents<engine::components::Scale>();
                    auto &hitboxes = registry.getComponents<rtype::components::Hitbox>();

                    float minX = 0;
                    float maxX = 0;
                    float minY = 0;
                    float maxY = 0;
                    bool worldFound = false;

                    auto zipper = engine::ecs::Zipper(scrolls, viewports);
                    auto it = zipper.begin();
                    if (it != zipper.end()) {
                        auto &&[_, scroll, viewport] = *it;
                        minX = scroll.getOffset();
                        maxX = minX + viewport.getWidth();
                        minY = 0;
                        maxY = viewport.getHeight();
                        worldFound = true;
                    }

                    if (worldFound) {
                        float scale = 1.0F;
                        if (registry.entityHasComponent<engine::components::Scale>(scales, entity))
                            scale = scales[entity]->getFactor();

                        if (registry.entityHasComponent<rtype::components::Hitbox>(hitboxes, entity) && registry.entityHasComponent<engine::components::Rectangle>(rectangles, entity)) {
                            float leftMargin = hitboxes[entity]->getLeftMargin() * scale;
                            float rightMargin = hitboxes[entity]->getRightMargin() * scale;
                            float topMargin = hitboxes[entity]->getTopMargin() * scale;
                            float bottomMargin = hitboxes[entity]->getBottomMargin() * scale;
                            float rectWidth = rectangles[entity]->getWidth() * scale;
                            float rectHeight = rectangles[entity]->getHeight() * scale;

                            float fNewX = static_cast<float>(newX);
                            float fNewY = static_cast<float>(newY);

                            if (fNewX + leftMargin < minX)
                                fNewX = minX - leftMargin;
                            if (fNewX + rectWidth - rightMargin > maxX)
                                fNewX = maxX - (rectWidth - rightMargin);
                            if (fNewY + topMargin < minY)
                                fNewY = minY - topMargin;
                            if (fNewY + rectHeight - bottomMargin > maxY)
                                fNewY = maxY - (rectHeight - bottomMargin);

                            newX = static_cast<int16_t>(std::round(fNewX));
                            newY = static_cast<int16_t>(std::round(fNewY));
                        } else if (registry.entityHasComponent<engine::components::Rectangle>(rectangles, entity)) {
                            float width = rectangles[entity]->getWidth() * scale;
                            float height = rectangles[entity]->getHeight() * scale;

                            float fNewX = static_cast<float>(newX);
                            float fNewY = static_cast<float>(newY);

                            if (fNewX < minX)
                                fNewX = minX;
                            if (fNewX + width > maxX)
                                fNewX = maxX - width;
                            if (fNewY < minY)
                                fNewY = minY;
                            if (fNewY + height > maxY)
                                fNewY = maxY - height;

                            newX = static_cast<int16_t>(std::round(fNewX));
                            newY = static_cast<int16_t>(std::round(fNewY));
                        }
                    }
                }
                positions[entity]->setX(newX);
                positions[entity]->setY(newY);
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Client Logic: Failed to update position: " + std::string(e.what()));
        }
    }

    auto onEntityUpdateVelocity(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateVelocityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityUpdateVelocity(engine, event);
    }

    auto onEntityUpdateRectangle(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateRectangleEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityUpdateRectangle(engine, event);
    }

    auto onUIAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::UIActionEvent &event, const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void
    {
        rtype::logic::displayEvent(event);

        const std::string &action = event.getAction();

        if (action == "EXIT_GAME") {
            engine::logger::Logger::info("Button: Exit");

            engine->getEngine()->publish<rtype::events::UIButtonExitEvent>({});
        } else if (action == "GOTO_LOBBY_BROWSER") {
            engine::logger::Logger::info("Button: Lobby Browser");

            sceneManager->changeScene(11, true);
        } else if (action == "GOTO_SETTINGS") {
            engine::logger::Logger::info("Button: Settings");
        }
    }

    auto onDevDirectConnect(const std::shared_ptr<Handler> &handler, const rtype::events::DevDirectConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendDevDirectConnect(handler, event);
        }
    }
}
