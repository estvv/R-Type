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
        myNetworkID(static_cast<uint32_t>(-1)),
        isRunning(true),
        _isDisconnecting(false),
        _wrapper(std::make_shared<graphic::raylib::RaylibWrapper>()),
        _client(std::make_shared<::game::network::handlers::ClientHandler>(host, port))
    {
        this->_wrapper->init(W_WIDTH, W_HEIGHT, "R-Type - Client", MAX_FPS);
        this->_gameEngine = std::make_unique<game::core::GameEngine>();
        if (isDevMode) {
            engine::logger::Logger::info("Developer mode enabled");
            // TODO envoyer op code de dev au serveur
        }
    }

    auto ClientApplication::init(const std::string &configPath) -> void
    {
        client::managers::setupComponents(this->_gameEngine);

        engine::config::JsonObject clientConfig(configPath);

        this->_initConfig(clientConfig);
        client::managers::setupSystems(this->_gameEngine, this->_client, this->_wrapper);

        bool running = this->isRunning.load();
        client::managers::setupSubscribers(this->_gameEngine, this->_client, this->myNetworkID, running);

        this->_loadAssets(clientConfig);

        auto clientEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();

        this->_gameEngine->getEngine()->getRegistry().addComponent(clientEntity, ClientDriver{this->_client});

        managers::SceneManager manager(this->_gameEngine);

        manager.init(configPath);
        manager.changeScene(10);
    }

    auto ClientApplication::_initConfig(const engine::config::JsonObject &clientConfig) -> void
    {
        engine::config::JsonObject rtypeConfig((std::string)(clientConfig["game"]));

        this->_gameEngine->fetchComponents(rtypeConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(rtypeConfig));

        this->_gameEngine->fetchComponents(clientConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(clientConfig));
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
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->myNetworkID, rtype::enums::GameAction::MOVE_UP));
            // if (this->myNetworkID != -1) {
            // }
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->myNetworkID, rtype::enums::GameAction::MOVE_DOWN));
            // if (this->myNetworkID != -1) {
            // }
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->myNetworkID, rtype::enums::GameAction::MOVE_LEFT));
            // if (this->myNetworkID != -1) {
            // }
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->myNetworkID, rtype::enums::GameAction::MOVE_RIGHT));
            // if (this->myNetworkID != -1) {
            // }
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::SHOOT), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->myNetworkID, rtype::enums::GameAction::SHOOT));
            // if (this->myNetworkID != -1) {
            // }
        });

        return inputSystem;
    }

    auto ClientApplication::_loadAssets(const engine::config::JsonObject &clientConfig) -> void
    {
        graphic::managers::AssetLoader::loadTextures(this->_wrapper, clientConfig);

        graphic::managers::AssetLoader::loadSounds(this->_wrapper, clientConfig);
    }

    auto ClientApplication::run(void) -> void
    {
        while (this->isRunning) {
            if (this->_isDisconnecting) {
                continue;
            }

            if (!this->_wrapper->windowIsOpen()) {
                this->_isDisconnecting = true;
                this->_gameEngine->getEngine()->publish<rtype::events::NetworkDisconnectEvent>({rtype::enums::EventOrigin::LOCAL, this->_client->getClientEndpoint(), this->myNetworkID});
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
