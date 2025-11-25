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

        this->_server = std::make_shared<network::Server>(std::stoi(port));

        this->_initComponents();
        this->_initSystems();
    }

    auto ServerApplication::_initComponents(void) -> void
    {
        // this->_registry.registerComponent<components::Position>();
        // this->_registry.registerComponent<components::Velocity>();
        this->_registry.registerComponent<components::NetworkClient>();
        this->_registry.registerComponent<components::NetworkServer>();
    }

    auto ServerApplication::_initSystems(void) -> void
    {
        // this->_registry.addSystem<components::Position, components::Velocity>(systems::MovementSystem());
        this->_registry.addSystem<components::NetworkServer>(systems::NetworkReceiveSystem(this->_server));
        // this->_registry.addSystem<network::Packet>(systems::NetworkSendSystem(this->_server));
    }

    auto ServerApplication::_initEntities(void) -> void
    {
        auto server = this->_registry.spawnEntity();

        this->_registry.addComponent(server, components::NetworkServer{this->_server});
    }

    auto ServerApplication::run(void) -> void
    {
        while (this->_isRunning) {
            this->_registry.runSystems();
            // while (this->_server->hasMessages()) {
            //     auto msg = this->_server->popMessage();
            //     std::cout << "Received Opcode: " << (int)msg.getPacket().getOpcode() << "\n";
            // }
        }
    }
}
