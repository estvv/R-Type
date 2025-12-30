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

    auto onNetworkConnect(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::NetworkConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        uint32_t networkId = getNextNetworkId();

        engine->getEngine()->publish<rtype::events::NetworkConnectAckEvent>({rtype::enums::EventOrigin::LOCAL, networkId});
    }

    auto onNetworkConnectAck(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendNetworkConnectAck(handler, event);
        }
    }

    auto onNetworkDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkDisconnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendNetworkDisconnect(handler, event);
        }
        handler->removeClient(event.getSender());
    }

    auto onNetworkPing(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPingEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine->getEngine()->publish<rtype::events::NetworkPongEvent>({rtype::enums::EventOrigin::LOCAL, event.getSender(), event.getValue()});
        } else {
            server::protocol::handleSendNetworkPing(handler, event);
        }
    }

    auto onNetworkPong(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPongEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendNetworkPong(handler, event);
        }
    }

    auto onLobbyFetch(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::LobbyFetchEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine->getEngine()->publish<rtype::events::LobbyFetchAckEvent>({rtype::enums::EventOrigin::LOCAL, 0, {}}); //! TODO METTRE DES VRAIES VALEURS POUR LES PARAMETRES
        }
    }

    auto onLobbyFetchAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyFetchAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyFetchAck(handler, event);
        }
    }

    auto onLobbyCreate(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &, const rtype::events::LobbyCreateEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        engine->getEngine()->publish<rtype::events::LobbyCreateAckEvent>({rtype::enums::EventOrigin::LOCAL, 0, 1}); //! TODO METTRE DES VRAIES VALEURS POUR LES PARAMETRES
    }

    auto onLobbyCreateAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            // TODO: send ack to client
            server::protocol::handleSendLobbyCreateAck(handler, event);
        }
    }

    auto onLobbyDelete(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &, const rtype::events::LobbyDeleteEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onLobbyJoin(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &, const rtype::events::LobbyJoinEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            // TODO implémenter la logique de mettre un joueur dans un lobby
            //! On a son networkId, le lobbyId et le password
            engine->getEngine()->publish<rtype::events::LobbyJoinAckEvent>({rtype::enums::EventOrigin::LOCAL, 0});
            engine->getEngine()->publish<rtype::events::LobbyPlayerJoinedEvent>(
                {rtype::enums::EventOrigin::LOCAL, event.getNetworkId(), std::string("Player")}); //! TODO METTRE LE VRAI USERNAME, A RECUPERER AUPARAVANT
            engine->getEngine()->publish<rtype::events::LobbyStatusEvent>(
                {rtype::enums::EventOrigin::LOCAL, event.getNetworkId(), event.getLobbyId(), {}, {}, {}}); //! TODO METTRE LE VRAI STATUS DU LOBBY
        }
    }

    auto onLobbyJoinAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyJoinAck(handler, event);
        }
    }

    auto onLobbyLeave(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyLeaveEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        // TODO implémenter la logique de faire sortir un joueur d'un lobby
        //! On a son networkId
        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyLeave(handler, event);
        }
        engine->getEngine()->publish<rtype::events::LobbyPlayerLeftEvent>({rtype::enums::EventOrigin::LOCAL, event.getNetworkId()}); //! TODO METTRE LE VRAI USERNAME, A RECUPERER AUPARAVANT
    }

    auto onLobbyKick(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &, const rtype::events::LobbyKickEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        // TODO implémenter la logique de kicker un joueur d'un lobby
        //! On a son networkId
        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine->getEngine()->publish<rtype::events::LobbyLeaveEvent>({rtype::enums::EventOrigin::LOCAL, event.getKickedNetworkId()});
        }
    }

    auto onLobbyPlayerJoined(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyPlayerJoinedEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyPlayerJoined(handler, event);
        }
    }

    auto onLobbyPlayerLeft(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyPlayerLeftEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyPlayerLeft(handler, event);
        }
    }

    auto onLobbyReady(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyReadyEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            server::protocol::handleSendLobbyReady(handler, event);
        }
    }

    auto onLobbyMessage(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &, const rtype::events::LobbyMessageEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        engine::logger::Logger::info("Client " + std::to_string(event.getSenderNetworkId()) + " says: " + event.getMessage());
    }

    auto onLobbyStatus(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyStatusEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyStatus(handler, event);
        }
    }

    auto onGameStart(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::GameStartEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendGameStart(handler, event);
        }
    }

    auto onGameUpdateMetadata(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::GameUpdateMetadataEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendGameUpdateMetadata(handler, event);
        }
    }

    auto onGameClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameClientActionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            rtype::logic::onGameClientAction(engine, event);
            // if (event.getAction() == rtype::enums::GameAction::SHOOT) {
            //     server::logic::onShootInput(engine, event);
            // } else {
            // }
        }
    }

    auto onGameFinished(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::GameFinishedEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendGameFinished(handler, event);
        }
    }

    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntitySpawnEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendEntitySpawn(handler, event);
            rtype::logic::onEntitySpawn(engine, event);
        }
    }

    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityKillEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendEntityKill(handler, event);
            rtype::logic::onEntityKill(engine, event);
        }
    }

    auto onEntityMove(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityMoveEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendEntityMove(handler, event);
            rtype::logic::onEntityMove(engine, event);
        }
    }

    // auto onShootInput(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityInputEvent &event) -> void
    // {
    //     auto &registry = engine->getEngine()->getRegistry();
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

    //             engine->getEngine()->publish<rtype::events::EntitySpawnEvent>({rtype::enums::EventOrigin::LOCAL, getNextNetworkId(), engine->getTemplateId(projectileName), spawnX, spawnY});

    //             engine::logger::Logger::info("Player " + std::to_string(netId.getID()) + " fired " + projectileName);
    //             break;
    //         }
    //     }
    // }

    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityCollisionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendEntityCollision(handler, event);
            rtype::logic::onEntityCollision(engine, event);
        }
    }

    // auto onDamage(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::CollisionEvent &event) -> void
    // {
    //     rtype::logic::displayEvent(event);

    //     (void)handler;
    //     (void)engine;
    //     rtype::logic::onDamage(engine, event);
    // }

    // auto onEnemyShoot(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EnemyShootEvent &event) -> void
    // {
    //     auto &registry = engine->getEngine()->getRegistry();
    //     auto shooterEntity = rtype::logic::findEntityByNetworkID(registry, event.getShooterNetworkId());

    //     auto &positions = registry.getComponents<rtype::components::Position>();
    //     auto &weapons = registry.getComponents<rtype::components::Weapon>();

    //     if (shooterEntity < positions.size() && positions[shooterEntity] && shooterEntity < weapons.size() && weapons[shooterEntity]) {
    //         float spawnX = positions[shooterEntity]->getX() - 30.0F;
    //         float spawnY = positions[shooterEntity]->getY();
    //         std::string projectileName = weapons[shooterEntity]->getProjectileRef();

    //         engine->getEngine()->publish<rtype::events::SpawnEvent>({rtype::enums::EventOrigin::LOCAL, getNextNetworkId(), engine->getTemplateId(projectileName), spawnX, spawnY});

    //         engine::logger::Logger::debug("Enemy " + std::to_string(event.getShooterNetworkId()) + " fired " + projectileName);
    //     }
    // }

    auto onDevDirectConnect(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::DevDirectConnectEvent &event,
                            const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine::logger::Logger::info("Dev Direct Connect received for Map ID: " + std::to_string(event.getMapId()));

            uint32_t networkId = getNextNetworkId();

            server::protocol::handleSendNetworkConnectAck(handler, {rtype::enums::EventOrigin::LOCAL, networkId});

            std::string mapPath = "";

            engine::config::JsonObject serverConfig(std::string("config/server-config.json"));

            engine::config::JsonObject scenesConfig = serverConfig["scenes"];

            for (auto &key : scenesConfig.getKeys()) {
                auto sceneData = scenesConfig[key];
                if (static_cast<int>(sceneData["id"]) == event.getMapId()) {
                    mapPath = static_cast<std::string>(sceneData["path"]);
                    break;
                }
            }

            if (mapPath.empty()) {
                engine::logger::Logger::error("Map ID " + std::to_string(event.getMapId()) + " not found in config.");
                return;
            }

            sceneManager->init(serverConfig);

            networkId = getNextNetworkId();

            engine->getEngine()->publish<rtype::events::EntitySpawnEvent>({rtype::enums::EventOrigin::LOCAL, networkId, 1, 100, 500});

            server::protocol::handleSendGameStart(handler, {rtype::enums::EventOrigin::LOCAL, 1});
        }
    }
}
