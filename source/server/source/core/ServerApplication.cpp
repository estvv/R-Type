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
        _isRunning(true), _engine(std::make_unique<engine::core::Engine>()), _server(std::make_shared<engine::network::handlers::ServerHandler>(std::stoi(port)))
    {
        this->_setupComponents();
        this->_setupSystems();
        this->_setupNetwork();
    }

    auto ServerApplication::_setupComponents(void) -> void
    {
        this->_engine->registerComponent<game::components::Position>();
        this->_engine->registerComponent<game::components::Velocity>();
        this->_engine->registerComponent<ServerDriver>();
    }

    auto ServerApplication::_setupSystems(void) -> void
    {
    }

    auto ServerApplication::_setupNetwork(void) -> void
    {
        this->_engine->subscribe<game::events::PingEvent>([this](const game::events::PingEvent &event) -> void {
            server::protocol::handleReceivedPing(event.getData());

            this->_engine->publish<game::events::PongEvent>({event.getData()});
        });

        this->_engine->subscribe<game::events::PongEvent>([this](const game::events::PongEvent &event) -> void {
            engine::network::Packet pong;
            pong << "Pong from server to client";

            engine::network::NetworkData data(pong, event.getData().getEndpoint());

            server::protocol::handleSendPong(this->_server, data);
        });

        auto receiveSystem = ServerReceiveSystem(this->_server);

        receiveSystem.setHandler(game::protocol::OpCode::PING, [this](engine::ecs::Registry &, const auto &, engine::network::NetworkData &data) -> void {
            this->_engine->publish<game::events::PingEvent>({data});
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
