/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Lobby
*/

#include "managers/Lobby.hpp"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include "components/Life.hpp"
#include "components/PlayerStats.hpp"
#include "logic/RTypeLogic.hpp"
#include "managers/ServerDatabase.hpp"
#include "managers/ServerSetup.hpp"

namespace server::managers
{
    Lobby::Lobby(uint32_t id, uint32_t ownerId, uint8_t maxPlayers, const std::string &name, const std::shared_ptr<ServerDatabase> &database) :
        _id(id), _ownerId(ownerId), _maxPlayers(maxPlayers), _name(name), _isRunning(false), _isFinished(false), _database(database)
    {
    }

    Lobby::~Lobby()
    {
        this->stopGame();
    }

    auto Lobby::broadcast(const std::shared_ptr<game::network::handlers::ServerHandler> &handler, const game::network::Packet &packet, uint32_t excludeId) -> void
    {
        for (const auto &[id, info] : this->_players) {
            if (id == excludeId) {
                continue;
            }
            handler->sendTo(packet, id);
        }
    }

    auto Lobby::addPlayer(uint32_t networkId, const game::network::Endpoint &endpoint, const std::string &username) -> void
    {
        this->_players[networkId] = {.endpoint = endpoint, .username = username, .isReady = false};
        if (this->_networkHandler) {
            this->_networkHandler->addClient(networkId, endpoint, username);
        }
    }

    auto Lobby::removePlayer(uint32_t networkId) -> void
    {
        this->_players.erase(networkId);
        if (this->_networkHandler) {
            this->_networkHandler->removeClient(networkId);
        }
        if (this->_players.empty()) {
            this->stopGame();
            this->_isFinished = true;
        }
    }

    auto Lobby::hasPlayer(uint32_t networkId) const -> bool
    {
        return this->_players.find(networkId) != this->_players.end();
    }

    auto Lobby::getPlayer(uint32_t networkId) const -> PlayerInfo
    {
        if (this->hasPlayer(networkId)) {
            return this->_players.at(networkId);
        }
        return {};
    }

    auto Lobby::getPlayers(void) const -> const std::map<uint32_t, PlayerInfo> &
    {
        return this->_players;
    }

    auto Lobby::setPlayerReady(uint32_t networkId, bool isReady) -> void
    {
        if (this->hasPlayer(networkId)) {
            this->_players[networkId].isReady = isReady;
        }
    }

    auto Lobby::areAllPlayersReady(void) const -> bool
    {
        if (this->_players.empty()) {
            return false;
        }

        return std::ranges::all_of(this->_players, [](const auto &pair) -> bool {
            return pair.second.isReady;
        });
    }

    auto Lobby::getPlayerCount(void) const -> uint8_t
    {
        return static_cast<uint8_t>(this->_players.size());
    }

    auto Lobby::getId(void) const -> uint32_t
    {
        return this->_id;
    }

    auto Lobby::getOwnerId(void) const -> uint32_t
    {
        return this->_ownerId;
    }

    auto Lobby::setOwnerId(uint32_t ownerId) -> void
    {
        this->_ownerId = ownerId;
    }

    auto Lobby::setMaxPlayers(uint8_t maxPlayers) -> void
    {
        this->_maxPlayers = maxPlayers;
    }

    auto Lobby::getMaxPlayers(void) const -> uint8_t
    {
        return this->_maxPlayers;
    }

    auto Lobby::getName(void) const -> const std::string &
    {
        return this->_name;
    }

    auto Lobby::isFull(void) const -> bool

    {

        return this->getPlayerCount() >= this->_maxPlayers;
    }

    auto Lobby::startGame(const std::shared_ptr<game::network::handlers::ServerHandler> &mainServer) -> void
    {
        if (this->_isRunning) {
            return;
        }

        this->_isFinished = false;
        this->_networkHandler = std::make_shared<LobbyNetworkHandler>(mainServer);

        for (const auto &[id, info] : this->_players) {
            this->_networkHandler->addClient(id, info.endpoint, info.username);
        }

        this->_gameEngine = std::make_shared<game::core::GameEngine>();
        auto sceneManager = std::make_shared<rtype::managers::SceneManager>(this->_gameEngine);

        server::managers::setup(this->_gameEngine, this->_networkHandler);
        server::managers::setupNetworkSystems(this->_gameEngine, this->_networkHandler);

        this->_deadPlayersStats.clear();
        this->_gameEngine->getEngine()->subscribe<rtype::events::EntityKillEvent>([this](const rtype::events::EntityKillEvent &event) -> void {
            try {
                auto &registry = this->_gameEngine->getEngine()->getRegistry();
                auto entity = rtype::logic::findEntityByNetworkID(registry, event.getNetworkId());
                auto &stats = registry.getComponents<rtype::components::PlayerStats>();

                if (entity < stats.size() && stats[entity]) {
                    server::managers::MatchStats matchStats = {
                        .isWin = false, .powerUpsTaken = stats[entity]->powerUpsTaken, .bulletsFired = stats[entity]->bulletsFired, .bulletsHit = stats[entity]->bulletsHit};
                    this->_deadPlayersStats.emplace_back(stats[entity]->username, matchStats);
                }
            } catch (...) {
                engine::logger::Logger::error("Failed to handle EntityKillEvent");
            }
        });

        server::managers::setupSubscribers(this->_gameEngine, this->_networkHandler, sceneManager, nullptr, this->_database);

        this->_gameEngine->getEngine()->subscribe<rtype::events::GameFinishedEvent>([this](const rtype::events::GameFinishedEvent &) -> void {
            this->_isRunning = false;
            this->_isFinished = true;

            try {
                auto &registry = this->_gameEngine->getEngine()->getRegistry();
                auto &stats = registry.getComponents<rtype::components::PlayerStats>();
                auto &lives = registry.getComponents<rtype::components::Life>();

                for (auto &&[i, stat] : engine::ecs::Zipper(stats)) {
                    server::managers::MatchStats matchStats = {.isWin = false, .powerUpsTaken = 0, .bulletsFired = 0, .bulletsHit = 0};
                    matchStats.bulletsFired = stat.bulletsFired;
                    matchStats.bulletsHit = stat.bulletsHit;
                    matchStats.powerUpsTaken = stat.powerUpsTaken;

                    if (registry.entityHasComponent<rtype::components::Life>(lives, i)) {
                        if (lives[i]->getHealth() > 0) {
                            matchStats.isWin = true;
                        }
                    }

                    if (this->_database) {
                        this->_database->registerGameResult(stat.username, matchStats);
                    }
                }

                for (const auto &[username, stat] : this->_deadPlayersStats) {
                    if (this->_database) {
                        this->_database->registerGameResult(username, stat);
                    }
                }
            } catch (const std::exception &e) {
                engine::logger::Logger::error("Failed to save game stats: " + std::string(e.what()));
            }
        });

        auto driverEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();

        this->_gameEngine->getEngine()->getRegistry().addComponent(driverEntity, server::managers::ServerDriver{this->_networkHandler});

        try {
            // static bool seeded = false;

            // if (!seeded) {
            //     std::srand(static_cast<unsigned int>(std::time(nullptr)));
            //     seeded = true;
            // }

            // int mapId = (std::rand() % 2) + 1;
            int mapId = 2;

            engine::config::JsonObject serverConfig(std::string("config/server-config.json"));

            this->_tickRate = static_cast<uint8_t>(serverConfig["network"]["ticks"]);

            sceneManager->init(serverConfig);
            sceneManager->changeScene(mapId);

            auto [_, mapPath] = sceneManager->getScenePath(mapId);
            engine::config::JsonObject mapConfig(mapPath);

            auto ids = std::vector<uint32_t>{};

            auto spawnPoints = mapConfig["spawn_points"].getArray();

            this->_gameEngine->getEngine()->publish<rtype::events::GameStartEvent>({rtype::enums::EventOrigin::LOCAL, static_cast<uint8_t>(mapId)});

            for (auto &[networkId, playerInfo] : this->_players) {
                server::logic::setPlayerName(networkId, playerInfo.username);

                ids.push_back(networkId);
                this->_gameEngine->getEngine()->publish<rtype::events::GameAssignIdEvent>({rtype::enums::EventOrigin::LOCAL, networkId, networkId});
            }

            for (std::size_t i = 0; i < ids.size(); i++) {
                const auto &spawnEntry = spawnPoints[i % spawnPoints.size()];

                server::logic::spawnNetworkEntity(this->_gameEngine->getEngine()->getEventManager(), spawnEntry, ids[i]);
            }

            this->_gameEngine->update();

            server::logic::spawnSetupEntities(this->_gameEngine->getEngine()->getEventManager(), mapConfig);

            auto &registry = this->_gameEngine->getEngine()->getRegistry();
            auto playerIt = this->_players.begin();
            for (uint32_t playerId : ids) {
                if (playerIt == this->_players.end())
                    break;
                try {
                    auto entity = rtype::logic::findEntityByNetworkID(registry, playerId);
                    rtype::components::PlayerStats playerStats;
                    playerStats.username = playerIt->second.username;
                    registry.addComponent(entity, std::move(playerStats));
                } catch (const std::exception &e) {
                    engine::logger::Logger::error("Failed to add PlayerStats: " + std::string(e.what()));
                }
                playerIt++;
            }

        } catch (const std::exception &e) {
            engine::logger::Logger::error("Failed to start lobby game: " + std::string(e.what()));
        }

        this->_isRunning = true;
        this->_gameThread = std::thread([this]() -> void {
            const auto TICK_DURATION = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(1.0 / 64.0));
            auto nextTickTime = std::chrono::high_resolution_clock::now();

            while (this->_isRunning) {
                this->_gameEngine->update();
                nextTickTime += TICK_DURATION;
                std::this_thread::sleep_until(nextTickTime);
            }
        });
    }

    auto Lobby::stopGame(void) -> void
    {
        this->_isRunning = false;
        if (this->_gameThread.joinable()) {
            this->_gameThread.join();
        }
        this->_gameEngine.reset();
        this->_networkHandler.reset();
    }

    auto Lobby::getNetworkHandler(void) const -> std::shared_ptr<LobbyNetworkHandler>
    {
        return this->_networkHandler;
    }

    auto Lobby::isGameRunning(void) const -> bool
    {
        return this->_isRunning;
    }

    auto Lobby::isFinished(void) const -> bool
    {
        return this->_isFinished;
    }
}
