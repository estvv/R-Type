/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerApplication
*/

#include "core/ServerApplication.hpp"

namespace server::core
{
    ServerApplication::ServerApplication(const std::string &port) :
        _isRunning(true), _engine(std::make_unique<engine::core::Engine>()), _server(std::make_shared<game::network::handlers::ServerHandler>(std::stoi(port)))
    {
        // engine::config::JsonObject config = engine:JsonObject::parseFile(configPath);

        this->_setupComponents();
        this->_setupSystems();
        this->_setupNetwork();
    }

    auto ServerApplication::_setupComponents(void) -> void
    {
        this->_engine->registerComponent<rtype::components::Position>();
        this->_engine->registerComponent<rtype::components::Velocity>();
        this->_engine->registerComponent<ServerDriver>();
    }

    auto ServerApplication::_setupSystems(void) -> void
    {
    }

    auto ServerApplication::_setupNetwork(void) -> void
    {
        this->_engine->subscribe<rtype::events::PingEvent>([this](const rtype::events::PingEvent &event) -> void {
            server::protocol::handleReceivedPing(event.getData());

            this->_engine->publish<rtype::events::PongEvent>({event.getData()});
        });

        this->_engine->subscribe<rtype::events::PongEvent>([this](const rtype::events::PongEvent &event) -> void {
            game::network::Packet pong;
            pong << "Pong from server to client";

            game::network::NetworkData data(pong, event.getData().getEndpoint());

            server::protocol::handleSendPong(this->_server, data);
        });

        auto receiveSystem = ServerReceiveSystem(this->_server);

        receiveSystem.setHandler(rtype::protocol::OpCode::PING, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_engine->publish<rtype::events::PingEvent>({data});
        });

        this->_engine->addSystem<ServerDriver>(receiveSystem);

        auto server = this->_engine->getRegistry().spawnEntity();

        this->_engine->getRegistry().addComponent(server, ServerDriver{this->_server});
    }

    auto ServerApplication::run(void) -> void
    {
        while (this->_isRunning) {
            this->_engine->update();
        }
    }
}
