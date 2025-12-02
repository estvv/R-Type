/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Application
*/

#include "core/ClientApplication.hpp"
#include "game/MapParser.hpp"

namespace core
{
    ClientApplication::ClientApplication(const std::string &host, const std::string &port)
    {
        this->_mapManager = game::MapManager();
        this->_registry     = ecs::Registry();
        this->_client       = std::make_shared<network::handlers::ClientHandler>(host, port);
        this->_eventManager = std::make_shared<managers::EventManager>();

        this->_wrapper        = std::make_shared<renderer::raylib::RaylibWrapper>();
        this->_textureFactory = std::make_unique<renderer::raylib::textures::RaylibTextureFactory>();

        this->_initLibs();

        this->_registerComponents();
        this->_registerSystems();
        this->_spawnEntities();

        this->_loadLevel("./example/map.json");
        this->_loadAssets();
    }

    auto ClientApplication::_initLibs(void) -> void
    {
        this->_wrapper->initWindow(W_WIDTH, W_HEIGHT, "R-Type - Client");
        this->_wrapper->setFPS(MAX_FPS);
        this->_wrapper->initAudioDevice();
    }

    auto ClientApplication::_registerComponents(void) -> void
    {
        this->_registry.registerComponent<components::Position>();
        this->_registry.registerComponent<components::Velocity>();
        this->_registry.registerComponent<components::Drawable>();
        this->_registry.registerComponent<components::Collider>();
        this->_registry.registerComponent<components::Controllable>();
        this->_registry.registerComponent<ClientDriver>();
        this->_registry.registerComponent<components::Life>();
        this->_registry.registerComponent<components::Drop>();
        this->_registry.registerComponent<components::Hitbox>();
        this->_registry.registerComponent<components::ParallaxLayer>();
    }

    auto ClientApplication::_registerSystems(void) -> void
    {
        this->_registry.addSystem<components::Position, components::Collider, components::Controllable>(systems::ClientCollisionSystem());
        this->_registry.addSystem<components::Controllable, components::Velocity>(systems::InputSystem(this->_wrapper));
        this->_registry.addSystem<components::Position, components::Drawable>(systems::RenderingSystem(this->_wrapper));
        this->_registry.addSystem<components::Position, components::ParallaxLayer>(systems::ParallaxSystem());

        this->_eventManager->subscribe<events::types::PingEventType>([this](const events::types::PingEventType &event) -> void {
            protocol::commandSendPing(this->_client, event.getData());
        });
        this->_eventManager->subscribe<events::types::PongEventType>([](const events::types::PongEventType &event) -> void {
            protocol::commandReceivedPong(event.getData());
        });

        auto receiveSystem = ClientReceiveSystem(this->_client);

        receiveSystem.setHandler(enums::OpCode::PONG, [this](ecs::Registry &, const auto &, network::NetworkData &data) -> void {
            this->_eventManager->publish<events::types::PongEventType>({data});
        });

        this->_registry.addSystem<ClientDriver>(receiveSystem);
    }

    auto ClientApplication::_spawnEntities(void) -> void
    {
        renderer::Asset playerAsset("PLAYER", "./assets/demon.jpg");

        auto texture = this->_textureFactory->createTexture(playerAsset);

        auto player = this->_registry.spawnEntity();

        this->_registry.addComponent(player, components::Position{100.0F, 100.0F});
        this->_registry.addComponent(player, components::Velocity{50.0F, 50.0F});
        this->_registry.addComponent(player, components::Controllable{5.0F});
        this->_registry.addComponent(player, components::Drawable{texture, 64.0F, 64.0F});
    }

    auto ClientApplication::_loadBackground(const game::Background &bg, const game::ScreenSize &screen) -> void
    {

        for (const auto &layer : bg.layers) {
            auto backgroundEntity = this->_registry.spawnEntity();

            renderer::Asset layerAsset("BACKGROUND_LAYER", "./assets/" + layer.sprite);
            auto            texture = this->_textureFactory->createTexture(layerAsset);

            this->_registry.addComponent(backgroundEntity, components::Drawable{texture, static_cast<float>(screen.width), static_cast<float>(screen.height)});
            this->_registry.addComponent(backgroundEntity, components::ParallaxLayer{layer.speed});
            this->_registry.addComponent(backgroundEntity, components::Position{0.0F, 0.0F});
        }
    }

    auto ClientApplication::_loadLevel(const std::string &filepath) -> void
    {
        game::MapParser mapParser(filepath);

        auto screen = mapParser.parseScreenSize();
        this->_wrapper->resizeWindow(screen.width, screen.height);

        auto background = mapParser.parseBackground();
        this->_loadBackground(background, screen);

        auto entities = mapParser.parseMapEntities();
        this->_mapManager.spawnEntitiesFromMap(this->_registry, entities);
    }

    auto ClientApplication::run(void) -> void
    {
        network::Packet ping(enums::OpCode::PING);
        ping << "Ping from client to server";

        network::NetworkData data(ping, this->_client->getServerEndpoint());

        this->_eventManager->publish<events::types::PingEventType>({data});

        while (this->_wrapper->windowIsOpen()) {
            if (this->_wrapper->isKeyPressed(enums::Key::ESCAPE)) {
                this->_wrapper->closeWindow();
            }
            this->_registry.runSystems();
        }
        this->_wrapper->closeAudioDevice();
    }
}
