/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientApplication
*/

#include "core/ClientApplication.hpp"

namespace client::core
{
    ClientApplication::ClientApplication(const std::string &host, const std::string &port, bool isDevMode) :
        _myNetworkID(0), _isRunning(true), _stopRequest(false), _isDisconnecting(false), _client(nullptr), _wrapper(nullptr), _gameEngine(nullptr), _sceneManager(nullptr), _isDevMode(isDevMode)
    {
        this->_client = std::make_shared<game::network::handlers::ClientHandler>(host, port);
        this->_wrapper = std::make_shared<graphic::raylib::RaylibWrapper>();
        this->_wrapper->init(W_WIDTH, W_HEIGHT, "R-Type - Client", MAX_FPS);
        this->_gameEngine = std::make_unique<game::core::GameEngine>();
        this->_sceneManager = std::make_shared<rtype::managers::SceneManager>(this->_gameEngine);
    }

    auto ClientApplication::init(const std::string &configPath) -> void
    {
        engine::config::JsonObject clientConfig(configPath);

        client::managers::setup(this->_gameEngine, this->_wrapper, this->_wrapper, clientConfig);
        client::managers::setupNetworkSystems(this->_gameEngine, this->_client);
        client::managers::setupSubscribers(this->_gameEngine, this->_client, this->_sceneManager, this->_wrapper);

        this->_sceneManager->init(clientConfig);

        this->_gameEngine->getEngine()->subscribe<rtype::events::NetworkConnectAckEvent>([this](const rtype::events::NetworkConnectAckEvent &event) -> void {
            this->_myNetworkID = event.getNetworkId();
            client::logic::onNetworkConnectAck(this->_gameEngine, this->_client, event, this->_sceneManager);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::EntitySpawnEvent>([this](const rtype::events::EntitySpawnEvent &event) -> void {
            client::logic::onEntitySpawn(this->_gameEngine, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::UIButtonExitEvent>([this](const rtype::events::UIButtonExitEvent &) -> void {
            this->_isRunning = false;
        });

        this->_loadAssets(clientConfig);

        auto clientEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();

        this->_gameEngine->getEngine()->getRegistry().addComponent(clientEntity, ClientDriver{this->_client});
        this->_initConfig(clientConfig);
    }

    auto ClientApplication::_initConfig(const engine::config::JsonObject &config) -> void
    {
        if (this->_isDevMode) {
            this->_gameEngine->getEngine()->publish<rtype::events::DevDirectConnectEvent>({rtype::enums::EventOrigin::LOCAL, static_cast<uint8_t>(config["devFirstScene"]), game::network::Endpoint{}});
            this->_sceneManager->changeScene(static_cast<int>(config["devFirstScene"]), true);
        } else {
            this->_sceneManager->changeScene(static_cast<int>(config["firstScene"]), true);
        }
    }

    auto ClientApplication::_loadAssets(const engine::config::JsonObject &clientConfig) -> void
    {
        engine::config::JsonObject rtypeClientConfig((std::string)(clientConfig["game"]));

        graphic::managers::AssetLoader::loadTextures(this->_wrapper, rtypeClientConfig);
        graphic::managers::AssetLoader::loadSounds(this->_wrapper, rtypeClientConfig);
    }

    auto ClientApplication::run(void) -> void
    {
        while (this->_isRunning) {
            if (this->_stopRequest) {
                this->_isDisconnecting = true;
                this->_gameEngine->getEngine()->publish<rtype::events::NetworkDisconnectEvent>({rtype::enums::EventOrigin::LOCAL, this->_client->getClientEndpoint()});
                this->_isRunning = false;
                continue;
            }

            if (this->_isDisconnecting) {
                continue;
            }

            if (!this->_wrapper->windowIsOpen()) {
                this->_isDisconnecting = true;
                this->_gameEngine->getEngine()->publish<rtype::events::NetworkDisconnectEvent>({rtype::enums::EventOrigin::LOCAL, this->_client->getClientEndpoint()});
                this->_isRunning = false;
                continue;
            }

            if (this->_wrapper->windowIsOpen()) {
                auto now = std::chrono::steady_clock::now();
                if (std::chrono::duration_cast<std::chrono::milliseconds>(now - this->_client->getLastPacketSentTime()).count() >= game::network::handlers::KEEP_ALIVE_TIMEOUT_MS) {
                    this->_client->sendTo(game::network::Packet(static_cast<uint8_t>(rtype::protocol::OpCode::NETWORK_ALIVE)));
                }

                this->_gameEngine->update();
            }
        }
        this->_wrapper->closeWindow();
        this->_wrapper->closeAudioDevice();
    }

    auto ClientApplication::stop(void) -> void
    {
        this->_stopRequest = true;
    }
}
