/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerApplication
*/

#include "core/ServerApplication.hpp"

namespace core
{
    ServerApplication::ServerApplication(const std::string &port) :
        _isRunning(true)
    {
        this->_registry = ecs::Registry();
        this->_server   = std::make_shared<network::handlers::ServerHandler>(std::stoi(port));

        this->_registerComponents();
        this->_registerSystems();
        this->_spawnEntities();
    }

    auto ServerApplication::_registerComponents(void) -> void
    {
        this->_registry.registerComponent<components::Position>();
        this->_registry.registerComponent<components::Velocity>();
        this->_registry.registerComponent<ServerDriver>();
    }

    auto ServerApplication::_registerSystems(void) -> void
    {
        auto receiveSystem = ServerReceiveSystem(this->_server);

        receiveSystem.setHandler(enums::OpCode::PING, [](ecs::Registry &r, const auto &server, network::NetworkData &data) -> void {
            auto serverHandler = std::static_pointer_cast<network::handlers::ServerHandler>(server);
            protocol::commandPing(r, serverHandler, data);
        });

        receiveSystem.setHandler(enums::OpCode::PONG, [](ecs::Registry &r, const auto &server, network::NetworkData &data) -> void {
            auto serverHandler = std::static_pointer_cast<network::handlers::ServerHandler>(server);
            protocol::commandPong(r, serverHandler, data);
        });
        this->_registry.addSystem<ServerDriver>(receiveSystem);
    }

    auto ServerApplication::_spawnEntities(void) -> void
    {
        auto server = this->_registry.spawnEntity();

        this->_registry.addComponent(server, ServerDriver{this->_server});
    }

    auto ServerApplication::run(void) -> void
    {
        while (this->_isRunning) {
            this->_registry.runSystems();
        }
    }
}
