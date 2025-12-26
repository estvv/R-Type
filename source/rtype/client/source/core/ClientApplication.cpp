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
        _myNetworkID(static_cast<uint32_t>(-1)),
        _isRunning(true),
        _isDisconnecting(false),
        _wrapper(std::make_shared<graphic::raylib::RaylibWrapper>()),
        _client(std::make_shared<::game::network::handlers::ClientHandler>(host, port)),
        _isDevMode(isDevMode)
    {
        this->_wrapper->init(W_WIDTH, W_HEIGHT, "R-Type - Client", MAX_FPS);
        this->_gameEngine = std::make_unique<game::core::GameEngine>();
    }

    auto ClientApplication::init(const std::string &configPath) -> void
    {
        client::managers::setupComponents(this->_gameEngine);

        engine::config::JsonObject clientConfig(configPath);

        client::managers::setupSystems(this->_gameEngine, this->_client, this->_wrapper);
        this->_gameEngine->addSystem<rtype::components::Controllable, game::components::NetworkID>(this->_setupKeybinds(this->_gameEngine->getEngine()->getEventManager()));

        client::managers::setupSubscribers(this->_gameEngine, this->_client);

        this->_gameEngine->getEngine()->subscribe<rtype::events::NetworkConnectAckEvent>([this](const rtype::events::NetworkConnectAckEvent &event) -> void {
            this->_myNetworkID = event.getNetworkId();
            client::logic::onNetworkConnectAck(this->_client, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::EntitySpawnEvent>([this](const rtype::events::EntitySpawnEvent &event) -> void {
            client::logic::onEntitySpawn(this->_gameEngine, event, this->_myNetworkID);
        });

        this->_loadAssets(clientConfig);

        auto clientEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();

        this->_gameEngine->getEngine()->getRegistry().addComponent(clientEntity, ClientDriver{this->_client});
        this->_initConfig(clientConfig);
    }

    auto ClientApplication::_initConfig(const engine::config::JsonObject &clientConfig) -> void
    {
        rtype::managers::SceneManager manager(this->_gameEngine);

        manager.init(clientConfig);
        if (this->_isDevMode) {
            this->_gameEngine->getEngine()->publish<rtype::events::DevDirectConnectEvent>({rtype::enums::EventOrigin::LOCAL, 1});
            manager.changeScene(1);
        } else {
            manager.changeScene(10);
        }
    }

    auto ClientApplication::_setupKeybinds(const std::shared_ptr<engine::managers::EventManager> &eventManager) -> client::systems::InputSystem
    {
        client::systems::InputSystem inputSystem(this->_wrapper, eventManager);

        for (const auto &keybind : clientConfig["keybinds"].getArray()) {
            auto keys = keybind.getKeys();

            if (keys.empty()) {
                continue;
            }

            const std::string &actionStr = keys[0];
            const std::string KEY_STR = static_cast<std::string>(keybind[actionStr]);

            if (STRING_TO_ACTION.find(actionStr) == STRING_TO_ACTION.end() || STRING_TO_KEY.find(KEY_STR) == STRING_TO_KEY.end()) {
                engine::logger::Logger::warn("Invalid keybind: " + actionStr + " -> " + KEY_STR);

                continue;
            }

            auto action = STRING_TO_ACTION.at(actionStr);
            auto key = STRING_TO_KEY.at(KEY_STR);

            inputSystem.bindKey(key, static_cast<unsigned int>(action), ACTION_TRIGGER_TYPE.find(action) != ACTION_TRIGGER_TYPE.end() && ACTION_TRIGGER_TYPE.at(action));
            inputSystem.bindAction(static_cast<unsigned int>(action), [this, eventManager, action]() -> void {
                if (this->_myNetworkID != -1) {
                    eventManager->publish(rtype::events::InputEvent(rtype::events::EventOrigin::LOCAL, this->_myNetworkID, action));
                }
            });

            engine::logger::Logger::debug("Keybind loaded: " + actionStr + " (" + KEY_STR + ")");
        }

        return inputSystem;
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
            if (this->_isDisconnecting) {
                continue;
            }

            if (!this->_wrapper->windowIsOpen()) {
                this->_isDisconnecting = true;
                this->_gameEngine->getEngine()->publish<rtype::events::NetworkDisconnectEvent>({rtype::enums::EventOrigin::LOCAL, this->_client->getClientEndpoint(), this->_myNetworkID});
                this->_isRunning = false;
                continue;
            }

            if (this->_wrapper->windowIsOpen()) {
                this->_gameEngine->update();
            }
        }
        this->_wrapper->closeWindow();
        this->_wrapper->closeAudioDevice();
    }
}
