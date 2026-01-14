/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Lobby
*/

#include "managers/Lobby.hpp"
#include <algorithm>
#include "managers/ServerSetup.hpp"

namespace server::managers
{
    Lobby::Lobby(uint32_t id, uint32_t ownerId, uint8_t maxPlayers, const std::string &name, const std::string &password) :
        _id(id), _ownerId(ownerId), _maxPlayers(maxPlayers), _name(name), _password(password), _isRunning(false)
    {
    }

    Lobby::~Lobby()
    {
        stopGame();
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
    }

    auto Lobby::hasPlayer(uint32_t networkId) const -> bool
    {
        return this->_players.find(networkId) != this->_players.end();
    }

    auto Lobby::getPlayer(uint32_t networkId) const -> PlayerInfo
    {
        if (hasPlayer(networkId)) {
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
        if (hasPlayer(networkId)) {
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

    auto Lobby::setPassword(const std::string &password) -> void
    {
        this->_password = password;
    }

    auto Lobby::getPassword(void) const -> const std::string &
    {
        return this->_password;
    }

    auto Lobby::isPublic(void) const -> bool
    {
        return this->_password.empty();
    }

    auto Lobby::isFull(void) const -> bool

    {

        return getPlayerCount() >= this->_maxPlayers;
    }

    auto Lobby::startGame(const std::shared_ptr<game::network::handlers::ServerHandler> &mainServer) -> void

    {

        if (this->_isRunning)
            return;

        this->_networkHandler = std::make_shared<LobbyNetworkHandler>(mainServer);

        for (const auto &[id, info] : this->_players) {

            this->_networkHandler->addClient(id, info.endpoint, info.username);
        }

        this->_gameEngine = std::make_shared<game::core::GameEngine>();

        auto sceneManager = std::make_shared<rtype::managers::SceneManager>(this->_gameEngine);

        server::managers::setup(this->_gameEngine);

        server::managers::setupNetworkSystems(this->_gameEngine, this->_networkHandler);

        // We pass nullptr for LobbyManager to prevent lobby operations from within the game

        server::managers::setupSubscribers(this->_gameEngine, this->_networkHandler, sceneManager, nullptr);

        try {

            engine::config::JsonObject serverConfig(std::string("config/server-config.json"));

            sceneManager->init(serverConfig);

            sceneManager->changeScene(2); // Start the game scene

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
        if (this->_isRunning) {
            this->_isRunning = false;
            if (this->_gameThread.joinable()) {
                this->_gameThread.join();
            }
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
}
