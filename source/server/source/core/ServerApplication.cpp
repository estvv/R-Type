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
        this->_registry     = ecs::Registry();
        this->_server       = std::make_shared<network::handlers::ServerHandler>(std::stoi(port));
        this->_eventManager = std::make_shared<managers::EventManager>();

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
        this->_eventManager->subscribe<events::types::PingEventType>([this](const events::types::PingEventType &event) -> void {
            protocol::commandReceivedPing(event.getData());

            this->_eventManager->publish<events::types::PongEventType>({event.getData()});
        });

        this->_eventManager->subscribe<events::types::PongEventType>([this](const events::types::PongEventType &event) -> void {
            network::Packet pong;
            pong << "Pong from server to client";

            network::NetworkData data(pong, event.getData().getEndpoint());

            protocol::commandSendPong(this->_server, data);
        });

        auto receiveSystem = ServerReceiveSystem(this->_server);

        receiveSystem.setHandler(enums::OpCode::PING, [this](ecs::Registry &, const auto &, network::NetworkData &data) -> void {
            this->_eventManager->publish<events::types::PingEventType>({data});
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
