/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerLogic
*/

#include "logic/ServerLogic.hpp"

namespace server::logic
{
    auto getPendingUsernames(void) -> std::unordered_map<uint32_t, std::string> &
    {
        static std::unordered_map<uint32_t, std::string> pendingUsernames;

        return pendingUsernames;
    }

    auto getNextNetworkId(void) -> uint32_t
    {
        static std::atomic<uint32_t> nextNetworkId{1};

        return nextNetworkId++;
    }

    auto spawnSetupEntities(const std::shared_ptr<engine::managers::EventManager> &eventManager, const engine::config::JsonObject &spawnsConfig) -> void
    {
        if (!spawnsConfig.hasKey("setup_entities")) {
            return;
        }

        auto setupEntitiesArray = spawnsConfig["setup_entities"].getArray();

        for (auto &spawnEntry : setupEntitiesArray) {
            spawnNetworkEntity(eventManager, spawnEntry, getNextNetworkId());
        }
    }

    static std::unordered_map<uint32_t, std::string> g_playerNames;

    auto setPlayerName(uint32_t networkId, const std::string &name) -> void
    {
        g_playerNames[networkId] = name;
    }

    auto getPlayerName(uint32_t networkId) -> std::string
    {
        if (g_playerNames.find(networkId) != g_playerNames.end()) {
            return g_playerNames[networkId];
        }
        return "Unknown";
    }

    auto spawnNetworkEntity(const std::shared_ptr<engine::managers::EventManager> &eventManager, const engine::config::JsonObject &spawnEntry, uint32_t networkId) -> void
    {
        eventManager->publish<rtype::events::EntitySpawnEvent>({rtype::enums::EventOrigin::LOCAL, networkId, static_cast<uint8_t>(spawnEntry["ref"])});

        if (spawnEntry.hasKey("position")) {
            int16_t spawnX = static_cast<int16_t>(spawnEntry["position"]["x"]);
            int16_t spawnY = static_cast<int16_t>(spawnEntry["position"]["y"]);

            eventManager->publish<rtype::events::EntityUpdatePositionEvent>({rtype::enums::EventOrigin::LOCAL, networkId, spawnX, spawnY});
        }

        if (spawnEntry.hasKey("velocity")) {
            int16_t velX = static_cast<int16_t>(spawnEntry["velocity"]["x"]);
            int16_t velY = static_cast<int16_t>(spawnEntry["velocity"]["y"]);

            eventManager->publish<rtype::events::EntityUpdateVelocityEvent>({rtype::enums::EventOrigin::LOCAL, networkId, velX, velY});
        }

        if (spawnEntry.hasKey("rectangle")) {
            int16_t rectW = static_cast<int16_t>(spawnEntry["rectangle"]["w"]);
            int16_t rectH = static_cast<int16_t>(spawnEntry["rectangle"]["h"]);

            eventManager->publish<rtype::events::EntityUpdateRectangleEvent>({rtype::enums::EventOrigin::LOCAL, networkId, rectW, rectH});
        }

        if (spawnEntry.hasKey("scroll")) {
            float speed = static_cast<float>(spawnEntry["scroll"]["speed"]);
            float offset = static_cast<float>(spawnEntry["scroll"]["offset"]);
            float stopX = static_cast<float>(spawnEntry["scroll"]["stop_x"]);

            eventManager->publish<rtype::events::EntityUpdateScrollEvent>({rtype::enums::EventOrigin::LOCAL, networkId, speed, offset, stopX});
        }
    }

    auto onNetworkConnect(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::NetworkConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        uint32_t networkId = getNextNetworkId();

        getPendingUsernames()[networkId] = event.getUsername();

        engine->getEngine()->publish<rtype::events::NetworkConnectAckEvent>({rtype::enums::EventOrigin::LOCAL, networkId, event.getEndpoint()});
    }

    auto onNetworkConnectAck(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        std::string username = "Player";
        auto &pending = getPendingUsernames();

        if (pending.find(event.getNetworkId()) != pending.end()) {
            username = pending[event.getNetworkId()];
            pending.erase(event.getNetworkId());
        }

        handler->addClient(event.getNetworkId(), event.getEndpoint(), username);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendNetworkConnectAck(handler, event);
        }
    }

    auto onNetworkDisconnect(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::NetworkDisconnectEvent &event,
                             const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendNetworkDisconnect(handler, event);
        }

        auto &pending = getPendingUsernames();
        const game::network::Endpoint &endpoint = event.getIssuer();

        uint32_t networkId = 0;
        try {
            networkId = handler->getClientNetworkID(endpoint);
        } catch (...) {
            engine::logger::Logger::warn("NetworkDisconnect: Unknown client attempted to disconnect.");
            return;
        }

        if (pending.find(networkId) != pending.end()) {
            pending.erase(networkId);
        }

        auto lobby = lobbyManager->getLobbyByPlayer(endpoint);
        if (lobby) {
            engine->getEngine()->publish<rtype::events::LobbyLeaveEvent>({rtype::enums::EventOrigin::NETWORK, endpoint});
        }

        handler->removeClient(endpoint);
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

    auto onLobbyFetch(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyFetchEvent &event,
                      const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() != rtype::enums::EventOrigin::NETWORK) {
            return;
        }

        const auto &endpoint = event.getIssuer();

        uint32_t requesterId = 0;
        try {
            requesterId = handler->getClientNetworkID(endpoint);
        } catch (...) {
            engine::logger::Logger::warn("LobbyFetch: Unknown client attempted to fetch lobbies.");
            return;
        }

        auto lobbies = lobbyManager->getLobbies();

        for (const auto &[id, lobby] : lobbies) {
            if (lobby->isGameRunning()) {
                continue;
            }
            engine->getEngine()->publish<rtype::events::LobbyDataEvent>(
                {rtype::enums::EventOrigin::LOCAL, requesterId, lobby->getId(), lobby->getOwnerId(), lobby->getName(), lobby->getPlayerCount()});
        }
    }

    auto onLobbyData(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyDataEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyData(handler, event);
        }
    }

    auto onLeaderboardFetch(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LeaderboardFetchEvent &event,
                            const std::shared_ptr<server::managers::ServerDatabase> &database) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() != rtype::enums::EventOrigin::NETWORK) {
            return;
        }

        const auto &endpoint = event.getIssuer();
        uint32_t requesterId = 0;
        try {
            requesterId = handler->getClientNetworkID(endpoint);
        } catch (...) {
            engine::logger::Logger::warn("LeaderboardFetch: Unknown client attempted to fetch leaderboard.");
            return;
        }

        auto allStats = database->getAllPlayerStats();

        struct CalculatedStats
        {
            public:
                server::managers::PlayerStats stats;
                float winRate;
                float accuracy;
        };

        std::vector<CalculatedStats> leaderboard;
        leaderboard.reserve(allStats.size());
        for (const auto &s : allStats) {
            leaderboard.push_back({s, s.getWinRate(), s.getAccuracy()});
        }

        std::sort(leaderboard.begin(), leaderboard.end(), [](const CalculatedStats &a, const CalculatedStats &b) -> bool {
            return a.winRate == b.winRate ? a.accuracy > b.accuracy : a.winRate > b.winRate;
        });

        for (size_t i = 0; i < leaderboard.size(); ++i) {
            const auto &entry = leaderboard[i];
            engine->getEngine()->publish<rtype::events::LeaderboardDataEvent>({rtype::enums::EventOrigin::LOCAL, requesterId, entry.stats.name, entry.stats.gamesPlayed, entry.stats.gamesWon,
                                                                               entry.stats.gamesLost, entry.stats.bulletsFired, entry.stats.bulletsHit, entry.winRate, entry.accuracy,
                                                                               static_cast<int>(i + 1)});
        }
    }

    auto onLeaderboardData(const std::shared_ptr<Handler> &handler, const rtype::events::LeaderboardDataEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLeaderboardData(handler, event);
        }
    }

    auto onLobbyCreate(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateEvent &event,
                       const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        rtype::logic::displayEvent(event);

        const game::network::Endpoint &endpoint = event.getIssuer();

        uint32_t networkId = 0;
        try {
            networkId = handler->getClientNetworkID(endpoint);
        } catch (...) {
            engine::logger::Logger::warn("LobbyCreate: Unknown client attempted to create lobby.");
            return;
        }

        if (lobbyManager->getLobbyByPlayer(endpoint)) {
            engine::logger::Logger::warn("LobbyCreate: Client " + std::to_string(networkId) + " is already in a lobby.");
            engine->getEngine()->publish<rtype::events::LobbyCreateAckEvent>({rtype::enums::EventOrigin::LOCAL, 1, 0, endpoint});
            return;
        }

        const uint32_t lobbyId = lobbyManager->createLobby(networkId, event.getMaxPlayers(), event.getLobbyName());
        auto lobby = lobbyManager->getLobby(lobbyId);

        if (lobby) {
            lobby->addPlayer(networkId, endpoint, handler->getClientUsername(networkId));

            auto newPlayerPacket =
                rtype::network::packLobbyPlayerEvent({rtype::enums::EventOrigin::LOCAL, networkId, rtype::enums::LobbyPlayerStatus::NOT_READY, handler->getClientUsername(networkId)}).getPacket();
            lobby->broadcast(handler, newPlayerPacket, 0);
        }

        uint8_t status = 0; // Success

        engine->getEngine()->publish<rtype::events::LobbyCreateAckEvent>({rtype::enums::EventOrigin::LOCAL, status, lobbyId, endpoint});
    }

    auto onLobbyCreateAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyCreateAck(handler, event);
        }
    }

    auto onLobbyDelete(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyDeleteEvent &event,
                       const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            return;
        }

        const game::network::Endpoint &issuerEndpoint = event.getIssuer();

        uint32_t ownerNetworkId = 0;
        try {
            ownerNetworkId = handler->getClientNetworkID(issuerEndpoint);
        } catch (...) {
            engine::logger::Logger::warn("NetworkDisconnect: Unknown client attempted to disconnect.");
            return;
        }
        auto lobby = lobbyManager->getLobbyByPlayer(issuerEndpoint);
        const std::string issuerEndpointString(issuerEndpoint.getAddress() + ":" + std::to_string(issuerEndpoint.getPort()));

        if (!lobby) {
            engine::logger::Logger::warn("LobbyDelete: Client " + issuerEndpointString + " is not in a lobby.");
            return;
        }

        if (lobby->getOwnerId() != ownerNetworkId) {
            engine::logger::Logger::warn("LobbyDelete: Client " + issuerEndpointString + " attempted to delete lobby " + std::to_string(lobby->getId()) + " but is not the owner.");
            return;
        }

        engine::logger::Logger::info("Deleting Lobby " + std::to_string(lobby->getId()) + " (Requested by Owner " + issuerEndpointString + ")");

        auto players = lobby->getPlayers();
        for (const auto &[netId, info] : players) {
            server::protocol::handleSendLobbyLeave(handler, {rtype::enums::EventOrigin::LOCAL, info.endpoint});
        }

        lobbyManager->deleteLobby(lobby->getId());
    }

    auto onLobbyJoin(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinEvent &event,
                     const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() != rtype::enums::EventOrigin::NETWORK) {
            return;
        }

        const game::network::Endpoint &endpoint = event.getIssuer();

        uint32_t networkId = 0;
        try {
            networkId = handler->getClientNetworkID(endpoint);
        } catch (...) {
            return;
        }

        if (lobbyManager->getLobbyByPlayer(endpoint)) {
            engine::logger::Logger::warn("LobbyJoin: Client " + std::to_string(networkId) + " is already in a lobby.");
            engine->getEngine()->publish<rtype::events::LobbyJoinAckEvent>({rtype::enums::EventOrigin::LOCAL, networkId, 1}); // Error
            return;
        }

        auto lobby = lobbyManager->getLobby(event.getLobbyId());

        if (!lobby) {
            engine::logger::Logger::warn("LobbyJoin: Lobby " + std::to_string(event.getLobbyId()) + " not found for Client " + std::to_string(networkId) + ".");
            engine->getEngine()->publish<rtype::events::LobbyJoinAckEvent>({rtype::enums::EventOrigin::LOCAL, networkId, 1}); // 1 = ERROR (Not found)
            return;
        }

        if (lobby->isFull()) {
            engine::logger::Logger::warn("LobbyJoin: Lobby " + std::to_string(lobby->getId()) + " is full. Client " + std::to_string(networkId) + " cannot join.");
            engine->getEngine()->publish<rtype::events::LobbyJoinAckEvent>({rtype::enums::EventOrigin::LOCAL, networkId, 2}); // 2 = FULL
            return;
        }

        if (lobby->isGameRunning()) {
            engine::logger::Logger::warn("LobbyJoin: Lobby " + std::to_string(lobby->getId()) + " is currently running. Client " + std::to_string(networkId) + " cannot join.");
            engine->getEngine()->publish<rtype::events::LobbyJoinAckEvent>({rtype::enums::EventOrigin::LOCAL, networkId, 3}); // 3 = GAME_RUNNING
            return;
        }

        lobby->addPlayer(networkId, endpoint, handler->getClientUsername(networkId));

        engine->getEngine()->publish<rtype::events::LobbyJoinAckEvent>({rtype::enums::EventOrigin::LOCAL, networkId, 0}); // 0 = OK

        auto newPlayerPacket =
            rtype::network::packLobbyPlayerEvent({rtype::enums::EventOrigin::LOCAL, networkId, rtype::enums::LobbyPlayerStatus::NOT_READY, handler->getClientUsername(networkId)}).getPacket();
        lobby->broadcast(handler, newPlayerPacket, 0);

        for (const auto &[id, info] : lobby->getPlayers()) {
            if (id == networkId) {
                continue;
            }
            auto status = info.isReady ? rtype::enums::LobbyPlayerStatus::READY : rtype::enums::LobbyPlayerStatus::NOT_READY;
            auto packet = rtype::network::packLobbyPlayerEvent({rtype::enums::EventOrigin::LOCAL, id, status, info.username}).getPacket();
            handler->sendTo(packet, networkId);
        }
    }

    auto onLobbyJoinAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyJoinAck(handler, event);
        }
    }

    auto onLobbyLeave(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyLeaveEvent &event,
                      const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyLeave(handler, event);
            return;
        }

        const auto &endpoint = event.getIssuer();

        auto lobby = lobbyManager->getLobbyByPlayer(endpoint);
        if (!lobby) {
            return;
        }

        uint32_t networkId = 0;
        std::string username;

        for (const auto &[id, info] : lobby->getPlayers()) {
            if (info.endpoint == endpoint) {
                networkId = id;
                username = info.username;
                break;
            }
        }

        if (networkId == 0)
            return;

        lobby->removePlayer(networkId);
        engine::logger::Logger::info("LobbyLeave: " + username + " (" + std::to_string(networkId) + ") left lobby " + std::to_string(lobby->getId()));

        server::protocol::handleSendLobbyLeave(handler, {rtype::enums::EventOrigin::LOCAL, endpoint});

        if (lobby->getPlayerCount() > 0) {
            auto leavePacket = rtype::network::packLobbyPlayerEvent({rtype::enums::EventOrigin::LOCAL, networkId, rtype::enums::LobbyPlayerStatus::LEFT, username}).getPacket();
            lobby->broadcast(handler, leavePacket);

            if (lobby->getOwnerId() == networkId) {
                uint32_t newOwnerId = lobby->getPlayers().begin()->first;
                lobby->setOwnerId(newOwnerId);

                engine::logger::Logger::info("Lobby " + std::to_string(lobby->getId()) + ": New owner is " + std::to_string(newOwnerId));

                auto ownerPacket = rtype::network::packLobbyDataEvent({rtype::enums::EventOrigin::LOCAL, 0, lobby->getId(), newOwnerId, lobby->getName(), lobby->getPlayerCount()}).getPacket();
                lobby->broadcast(handler, ownerPacket);
            }
        }

        if (lobby->getPlayerCount() == 0) {
            engine::logger::Logger::info("Lobby " + std::to_string(lobby->getId()) + " is empty. Deleting.");
            lobbyManager->deleteLobby(lobby->getId());
        }
    }

    auto onLobbyKick(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyKickEvent &event,
                     const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() != rtype::enums::EventOrigin::NETWORK) {
            return;
        }

        const game::network::Endpoint &ownerEndpoint = event.getIssuer();

        uint32_t ownerNetworkId = 0;
        try {
            ownerNetworkId = handler->getClientNetworkID(ownerEndpoint);
        } catch (...) {
            engine::logger::Logger::warn("LobbyKick: Unknown client attempted to kick.");
            return;
        }

        auto lobby = lobbyManager->getLobbyByPlayer(ownerEndpoint);
        if (!lobby) {
            return;
        }

        if (lobby->getOwnerId() != ownerNetworkId) {
            engine::logger::Logger::warn("LobbyKick: Player " + std::to_string(ownerNetworkId) + " tried to kick but is not owner.");
            return;
        }

        uint32_t targetId = event.getKickedNetworkId();
        if (!lobby->hasPlayer(targetId)) {
            return;
        }

        std::string kickedUsername = lobby->getPlayer(targetId).username;
        lobby->removePlayer(targetId);

        const game::network::Endpoint &targetEndpoint = handler->getClientEndpoint(targetId);
        server::protocol::handleSendLobbyLeave(handler, {rtype::enums::EventOrigin::LOCAL, targetEndpoint});

        engine::logger::Logger::info("LobbyKick: Player " + std::to_string(targetId) + " kicked from Lobby " + std::to_string(lobby->getId()));

        auto kickPacket = rtype::network::packLobbyPlayerEvent({rtype::enums::EventOrigin::LOCAL, targetId, rtype::enums::LobbyPlayerStatus::LEFT, kickedUsername}).getPacket();
        lobby->broadcast(handler, kickPacket);
    }

    auto onLobbyPlayer(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyPlayerEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendLobbyPlayer(handler, event);
        }
    }

    auto onLobbyReady(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyReadyEvent &event,
                      const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() != rtype::enums::EventOrigin::NETWORK) {
            return;
        }

        game::network::Endpoint endpoint;

        try {
            endpoint = handler->getClientEndpoint(event.getNetworkId());
        } catch (...) {
            engine::logger::Logger::warn("LobbyReady: Unknown client " + std::to_string(event.getNetworkId()));
            return;
        }

        auto lobby = lobbyManager->getLobbyByPlayer(endpoint);

        if (lobby) {
            lobby->setPlayerReady(event.getNetworkId(), event.getIsReady());

            auto packet = rtype::network::packLobbyReadyEvent(event).getPacket();

            lobby->broadcast(handler, packet, 0);

            if (lobby->getPlayerCount() > 0 && lobby->areAllPlayersReady()) {
                engine::logger::Logger::info("Lobby " + std::to_string(lobby->getId()) + " is ready to start!");

                lobby->startGame(handler);
            }
        }
    }

    auto onLobbyMessage(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyMessageEvent &event,
                        const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() != rtype::enums::EventOrigin::NETWORK) {
            return;
        }

        game::network::Endpoint senderEndpoint;
        try {
            senderEndpoint = handler->getClientEndpoint(event.getSenderNetworkId());
        } catch (...) {
            return;
        }

        auto lobby = lobbyManager->getLobbyByPlayer(senderEndpoint);
        if (lobby) {
            auto packet = rtype::network::packLobbyMessageEvent(event).getPacket();
            lobby->broadcast(handler, packet, 0);
        }
        engine::logger::Logger::info("Client " + std::to_string(event.getSenderNetworkId()) + " says: " + event.getMessage());
    }

    auto onGameAssignId(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::GameAssignIdEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendGameAssignIdEvent(handler, event);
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

    auto onGameUpdateScroll(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::GameUpdateScrollEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        server::protocol::handleSendGameUpdateScroll(handler, event);
    }

    auto onGameClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameClientActionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            float dt = event.getDt();

            if (dt > MAX_DT_THRESHOLD) {
                dt = MAX_DT_THRESHOLD;
            }

            rtype::events::GameClientActionEvent sanitizedEvent(event.getOrigin(), event.getNetworkId(), event.getAction(), event.getSequenceId(), dt);

            try {
                if (event.getAction() != rtype::enums::GameAction::SHOOT) {
                    rtype::logic::onMoveClientAction(engine, sanitizedEvent);
                } else {
                    server::logic::onShootClientAction(engine, sanitizedEvent);
                }
            } catch (...) {
                engine::logger::Logger::error("GameClientAction Logic Error");
            }
        }
    }

    auto onShootClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameClientActionEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = rtype::logic::findEntityByNetworkID(registry, event.getNetworkId());
            auto &weapons = registry.getComponents<rtype::components::Weapon>();

            if (entity < weapons.size() && weapons[entity]) {
                weapons[entity]->setShootingRequest(true);
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Weapon Logic Error: " + std::string(e.what()));
        }
    }

    auto onGameFinished(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const std::shared_ptr<rtype::managers::SceneManager> &,
                        const rtype::events::GameFinishedEvent &event) -> void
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

    auto processDamage(const std::shared_ptr<game::core::GameEngine> &engine, engine::ecs::Entity attacker, engine::ecs::Entity victim, uint32_t victimNetId, uint32_t networkIdA, uint32_t networkIdB,
                       engine::ecs::Entity entA, engine::ecs::SparseArray<rtype::components::Damage> &damages, engine::ecs::SparseArray<rtype::components::Life> &lives,
                       engine::ecs::SparseArray<rtype::components::Hitbox> &hitboxes, std::vector<uint32_t> &pendingKills) -> void
    {
        if (damages[attacker]) {
            int damage = damages[attacker]->getDamageAmount();

            if (lives[victim]) {
                if (!lives[victim]->isInvincible()) {
                    int16_t oldHealth = lives[victim]->getHealth();
                    lives[victim]->setHealth(static_cast<int16_t>(lives[victim]->getHealth() - damage));

                    if (oldHealth != lives[victim]->getHealth()) {
                        engine->getEngine()->publish(
                            rtype::events::GameUpdateMetadataEvent(rtype::enums::EventOrigin::LOCAL, victimNetId, 0, 0, getPlayerName(victimNetId), lives[victim]->getHealth()));
                    }

                    engine::logger::Logger::debug("Damage applied: " + std::to_string(damage) + " to NetID: " + std::to_string(victimNetId) + " Health: " + std::to_string(oldHealth) + " -> " +
                                                  std::to_string(lives[victim]->getHealth()));

                    if (lives[victim]->getHealth() <= 0) {
                        pendingKills.push_back(victimNetId);
                    }
                }
            } else {
                if (hitboxes[victim] && hitboxes[victim]->getType() != rtype::components::HitboxType::NONE) {
                    pendingKills.push_back(victimNetId);
                }
            }

            if (hitboxes[attacker] && (hitboxes[attacker]->getType() == rtype::components::HitboxType::ALLY_BULLET || hitboxes[attacker]->getType() == rtype::components::HitboxType::ENEMY_BULLET)) {
                uint32_t attackerNetId = (attacker == entA) ? networkIdA : networkIdB;
                pendingKills.push_back(attackerNetId);
            }
        }
    }

    auto processPowerUp(const std::shared_ptr<game::core::GameEngine> &engine, engine::ecs::Entity powerUpEnt, engine::ecs::Entity playerEnt, uint32_t powerUpNetId,
                        engine::ecs::SparseArray<rtype::components::PowerUp> &powerups, engine::ecs::SparseArray<rtype::components::Hitbox> &hitboxes,
                        engine::ecs::SparseArray<rtype::components::Speed> &speeds, engine::ecs::SparseArray<rtype::components::Weapon> &weapons,
                        engine::ecs::SparseArray<rtype::components::Life> &lives) -> void
    {
        if (powerups[powerUpEnt]) {
            auto &pu = powerups[powerUpEnt];

            if (hitboxes[playerEnt] && ((hitboxes[playerEnt]->getType() & rtype::components::HitboxType::ALLY) != rtype::components::HitboxType::NONE)) {
                bool consumed = false;

                if (pu->getType() == rtype::components::PowerUpType::SPEED_BOOST) {
                    if (speeds[playerEnt]) {
                        float currentSpeed = speeds[playerEnt]->getSpeed();
                        speeds[playerEnt]->setSpeed(currentSpeed + pu->getValue());
                        consumed = true;
                    }
                } else if (pu->getType() == rtype::components::PowerUpType::WEAPON_UPGRADE) {
                    if (weapons[playerEnt]) {
                        float currentRate = weapons[playerEnt]->getFireRate();
                        float newRate = currentRate - pu->getValue();
                        if (newRate < 0.1F)
                            newRate = 0.1F;
                        weapons[playerEnt]->setFireRate(newRate);
                        consumed = true;
                    }
                } else if (pu->getType() == rtype::components::PowerUpType::HEAL) {
                    if (lives[playerEnt]) {
                        int16_t maxHealth = lives[playerEnt]->getMaxHealth();
                        int16_t newHealth = static_cast<int16_t>(lives[playerEnt]->getHealth() + static_cast<int16_t>(pu->getValue()));

                        if (newHealth > maxHealth)
                            newHealth = maxHealth;

                        lives[playerEnt]->setHealth(newHealth);
                        consumed = true;
                    }
                } else {
                    weapons[playerEnt]->setProjectileRef(static_cast<uint8_t>(pu->getValue()));
                    if (pu->getType() == rtype::components::PowerUpType::BIG_WEAPON)
                        weapons[playerEnt]->setFireRate(0.5F);
                    else if (pu->getType() == rtype::components::PowerUpType::AI_TRACKING)
                        weapons[playerEnt]->setFireRate(0.8F);
                    else
                        weapons[playerEnt]->setFireRate(0.3F);
                    consumed = true;
                }

                if (consumed) {
                    engine->getEngine()->publish(rtype::events::EntityKillEvent(rtype::enums::EventOrigin::LOCAL, powerUpNetId));
                }
            }
        }
    }

    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityCollisionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            server::protocol::handleSendEntityCollision(handler, event);

            if (rtype::logic::onEntityCollision(engine, event)) {
                auto &registry = engine->getEngine()->getRegistry();

                try {
                    auto entA = rtype::logic::findEntityByNetworkID(registry, event.getNetworkIdA());
                    auto entB = rtype::logic::findEntityByNetworkID(registry, event.getNetworkIdB());

                    auto &damages = registry.getComponents<rtype::components::Damage>();
                    auto &lives = registry.getComponents<rtype::components::Life>();
                    auto &hitboxes = registry.getComponents<rtype::components::Hitbox>();
                    auto &powerups = registry.getComponents<rtype::components::PowerUp>();
                    auto &weapons = registry.getComponents<rtype::components::Weapon>();
                    auto &speeds = registry.getComponents<rtype::components::Speed>();

                    std::vector<uint32_t> pendingKills;

                    processDamage(engine, entA, entB, event.getNetworkIdB(), event.getNetworkIdA(), event.getNetworkIdB(), entA, damages, lives, hitboxes, pendingKills);
                    processDamage(engine, entB, entA, event.getNetworkIdA(), event.getNetworkIdA(), event.getNetworkIdB(), entA, damages, lives, hitboxes, pendingKills);

                    processPowerUp(engine, entA, entB, event.getNetworkIdA(), powerups, hitboxes, speeds, weapons, lives);
                    processPowerUp(engine, entB, entA, event.getNetworkIdB(), powerups, hitboxes, speeds, weapons, lives);

                    std::sort(pendingKills.begin(), pendingKills.end());
                    auto last = std::unique(pendingKills.begin(), pendingKills.end());
                    pendingKills.erase(last, pendingKills.end());

                    for (auto netId : pendingKills) {
                        engine->getEngine()->publish(rtype::events::EntityKillEvent(rtype::enums::EventOrigin::LOCAL, netId));
                    }

                } catch (const std::exception &e) {
                    engine::logger::Logger::error("Server Logic Error in onEntityCollision: " + std::string(e.what()));
                }
            }
        }
    }

    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityKillEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            auto &registry = engine->getEngine()->getRegistry();

            try {
                auto entity = rtype::logic::findEntityByNetworkID(registry, event.getNetworkId());
                auto &types = registry.getComponents<rtype::components::Type>();
                auto &ais = registry.getComponents<server::components::AIPattern>();

                engine::logger::Logger::debug("Check Death Logic for NetID: " + std::to_string(event.getNetworkId()) + " EntityID: " + std::to_string(entity));

                if (entity < types.size() && types[entity]) {
                    engine::logger::Logger::debug("Entity Type: " + std::to_string(types[entity]->getType()));
                    if (entity < ais.size() && ais[entity] && (ais[entity]->getType() & server::components::AIPatternType::BOSS)) {
                        engine->getEngine()->publish<rtype::events::GameFinishedEvent>({rtype::enums::EventOrigin::LOCAL, true});
                    }

                    if (types[entity]->getType() == 10) {
                        std::size_t playerCount = 0;

                        for (auto &&[i, type] : engine::ecs::Zipper(types)) {
                            if (type.getType() == 10) {
                                playerCount++;
                            }
                        }

                        engine::logger::Logger::debug("Player Count: " + std::to_string(playerCount));

                        if (playerCount <= 1) {
                            engine->getEngine()->publish<rtype::events::GameFinishedEvent>({rtype::enums::EventOrigin::LOCAL, false});
                        }
                    }
                } else {
                    engine::logger::Logger::warn("Entity has no Type component or out of bounds.");
                }
            } catch (const std::exception &e) {
                engine::logger::Logger::error("Error in death logic: " + std::string(e.what()));
            }
            server::protocol::handleSendEntityKill(handler, event);
            rtype::logic::onEntityKill(engine, event);
        }
    }

    auto onEntityUpdatePosition(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdatePositionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            rtype::logic::onEntityUpdatePosition(engine, event);
            server::protocol::handleSendEntityUpdatePosition(handler, event);
        }
    }

    auto onEntityUpdateVelocity(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdateVelocityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            rtype::logic::onEntityUpdateVelocity(engine, event);
            server::protocol::handleSendEntityUpdateVelocity(handler, event);
        }
    }

    auto onEntityUpdateRectangle(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdateRectangleEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            rtype::logic::onEntityUpdateRectangle(engine, event);
            server::protocol::handleSendEntityUpdateRectangle(handler, event);
        }
    }

    auto onEntityUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdateScrollEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            rtype::logic::onEntityUpdateScroll(engine, event);
            server::protocol::handleSendEntityUpdateScroll(handler, event);
        }
    }

    auto onEntityUpdateState(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdateStateEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            rtype::logic::onEntityUpdateState(engine, event);
            server::protocol::handleSendEntityUpdateState(handler, event);
        }
    }

    auto onDevDirectConnect(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::DevDirectConnectEvent &event,
                            const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine::logger::Logger::info("Dev Direct Connect received for Map ID: " + std::to_string(event.getMapId()));

            uint32_t networkId = getNextNetworkId();

            handler->addClient(networkId, event.getEndpoint(), "Developer");

            server::protocol::handleSendNetworkConnectAck(handler, {rtype::enums::EventOrigin::LOCAL, networkId, event.getEndpoint()});

            auto [mapName, mapPath] = sceneManager->getScenePath(event.getMapId());

            if (mapPath.empty()) {
                engine::logger::Logger::error("Map ID " + std::to_string(event.getMapId()) + " not found in config.");
                return;
            }

            sceneManager->changeScene(event.getMapId());

            spawnSetupEntities(engine->getEngine()->getEventManager(), mapPath);

            engine::config::JsonObject mapConfig(mapPath);

            spawnNetworkEntity(engine->getEngine()->getEventManager(), mapConfig["spawn_points"].getArray()[0], getNextNetworkId());
        }
    }
}
