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
        this->_isDevMode = isDevMode;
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
        auto inputSystem = client::systems::InputSystem(this->_wrapper, eventManager);

        inputSystem.bindKey(engine::enums::Key::UP, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_UP), false);
        inputSystem.bindKey(engine::enums::Key::DOWN, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN), false);
        inputSystem.bindKey(engine::enums::Key::LEFT, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT), false);
        inputSystem.bindKey(engine::enums::Key::RIGHT, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT), false);
        inputSystem.bindKey(engine::enums::Key::Z, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_UP), false);
        inputSystem.bindKey(engine::enums::Key::S, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN), false);
        inputSystem.bindKey(engine::enums::Key::Q, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT), false);
        inputSystem.bindKey(engine::enums::Key::D, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT), false);
        inputSystem.bindKey(engine::enums::Key::SPACE, static_cast<unsigned int>(rtype::enums::GameAction::SHOOT), true);

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_UP), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::MOVE_UP));
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::MOVE_DOWN));
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::MOVE_LEFT));
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::MOVE_RIGHT));
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::SHOOT), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::SHOOT));
        });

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
