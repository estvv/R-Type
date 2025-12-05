/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientApplication
*/

#include "core/ClientApplication.hpp"

namespace client::core
{
    ClientApplication::ClientApplication(const std::string &host, const std::string &port) :
        _engine(std::make_unique<::game::core::Engine>()),
        _wrapper(std::make_shared<graphic::raylib::RaylibWrapper>()),
        _textureFactory(std::make_unique<graphic::raylib::textures::RaylibTextureFactory>()),
        _client(std::make_shared<::game::network::handlers::ClientHandler>(host, port)),
        _mapManager()
    {
        this->_wrapper->initWindow(768, 512, "R-Type - Client");
        this->_wrapper->setFPS(60);
        this->_wrapper->initAudioDevice();

        this->_setupComponents();
        this->_setupSystems();
        this->_setupNetwork();

        this->_mapManager = game::MapManager();

        auto player = this->_engine->getRegistry().spawnEntity();

        graphic::Asset playerAsset("player", "./assets/skimmer.png");

        this->_engine->getRegistry().addComponent(player, rtype::components::Position{100.0F, 100.0F});
        this->_engine->getRegistry().addComponent(player, rtype::components::Velocity{1.0F, 1.0F});
        this->_engine->getRegistry().addComponent(player, rtype::components::Collider{64.0F, 64.0F});
        this->_engine->getRegistry().addComponent(player, rtype::components::Controllable{5.0F});
        this->_engine->getRegistry().addComponent(player, graphic::components::Drawable{this->_textureFactory->createTexture(playerAsset), 64.0F, 64.0F});

        auto client = this->_engine->getRegistry().spawnEntity();

        this->_engine->getRegistry().addComponent(client, ClientDriver{this->_client});
        this->_loadLevel("./example/map.json");
    }

    auto ClientApplication::_setupComponents(void) -> void
    {
        this->_engine->registerComponent<rtype::components::Position>();
        this->_engine->registerComponent<rtype::components::Velocity>();
        this->_engine->registerComponent<rtype::components::Collider>();
        this->_engine->registerComponent<rtype::components::Controllable>();
        this->_engine->registerComponent<graphic::components::Drawable>();
        this->_engine->registerComponent<ClientDriver>();
        this->_engine->registerComponent<rtype::components::Life>();
        this->_engine->registerComponent<rtype::components::Drop>();
        this->_engine->registerComponent<rtype::components::Hitbox>();
        this->_engine->registerComponent<rtype::components::ParallaxLayer>();
    }

    auto ClientApplication::_setupSystems(void) -> void
    {
        this->_engine->addSystem<rtype::components::Controllable, rtype::components::Velocity>(graphic::systems::InputSystem(this->_wrapper));
        this->_engine->addSystem<rtype::components::Position, rtype::components::Velocity>(rtype::systems::MovementSystem());
        this->_engine->addSystem<rtype::components::Position, graphic::components::Drawable>(graphic::systems::RenderingSystem(this->_wrapper));
        this->_engine->addSystem<rtype::components::Position, rtype::components::ParallaxLayer>(graphic::systems::ParallaxSystem());
    }

    auto ClientApplication::_setupNetwork(void) -> void
    {
        auto receiveSystem = ClientReceiveSystem(this->_client);

        receiveSystem.setHandler(rtype::protocol::OpCode::PONG, [this](engine::ecs::Registry &, const auto &, ::game::network::NetworkData &data) -> void {
            this->_engine->publish<rtype::events::PongEvent>({data});
        });

        this->_engine->addSystem<ClientDriver>(receiveSystem);

        this->_engine->subscribe<rtype::events::PingEvent>([this](const rtype::events::PingEvent &event) -> void {
            client::protocol::handleSendPing(this->_client, event.getData());
        });

        this->_engine->subscribe<rtype::events::PongEvent>([](const rtype::events::PongEvent &event) -> void {
            client::protocol::handleReceivedPong(event.getData());
        });

        auto clientEntity = this->_engine->getRegistry().spawnEntity();

        this->_engine->getRegistry().addComponent(clientEntity, ClientDriver{this->_client});
    }

    auto ClientApplication::_loadBackground(const game::Background &bg, const game::ScreenSize &screen) -> void
    {
        for (const auto &layer : bg.layers) {
            auto backgroundEntity = this->_engine->getRegistry().spawnEntity();

            graphic::Asset layerAsset("BACKGROUND_LAYER", "./assets/" + layer.sprite);
            auto           texture = this->_textureFactory->createTexture(layerAsset);

            this->_engine->getRegistry().addComponent(backgroundEntity, graphic::components::Drawable{texture, static_cast<float>(screen.width), static_cast<float>(screen.height)});
            this->_engine->getRegistry().addComponent(backgroundEntity, rtype::components::ParallaxLayer{layer.speed});
            this->_engine->getRegistry().addComponent(backgroundEntity, rtype::components::Position{0.0F, 0.0F});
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
        this->_mapManager.spawnEntitiesFromMap(this->_engine->getRegistry(), entities);
    }

    auto ClientApplication::run(void) -> void
    {
        ::game::network::Packet connectPacket(static_cast<uint8_t>(rtype::protocol::OpCode::PING));

        connectPacket << "Init Ping";
        this->_engine->publish<rtype::events::PingEvent>({::game::network::NetworkData(connectPacket, this->_client->getServerEndpoint())});

        while (this->_wrapper->windowIsOpen()) {
            if (this->_wrapper->isKeyPressed(engine::enums::Key::ESCAPE)) {
                this->_wrapper->closeWindow();
            }
            this->_engine->update();
        }

        this->_wrapper->closeAudioDevice();
    }
}
