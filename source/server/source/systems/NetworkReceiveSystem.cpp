/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkReceiveSystem
*/

#include "systems/NetworkReceiveSystem.hpp"

namespace systems
{
    NetworkReceiveSystem::NetworkReceiveSystem(std::shared_ptr<network::Server> server) :
        _server(server)
    {
        this->_handlers[enums::OpCode::CONNECT] = [this](ecs::Registry &r, std::shared_ptr<network::Server> s, network::Packet &p, network::Endpoint &e) {
            handleConnect(r, s, p, e);
        };

        this->_handlers[enums::OpCode::DISCONNECT] = [this](ecs::Registry &r, std::shared_ptr<network::Server> s, network::Packet &p, network::Endpoint &e) {
            handleDisconnect(r, s, p, e);
        };

        this->_handlers[enums::OpCode::PING] = [this](ecs::Registry &r, std::shared_ptr<network::Server> s, network::Packet &p, network::Endpoint &e) {
            handlePing(r, s, p, e);
        };
    }

    void NetworkReceiveSystem::operator()(ecs::Registry &registry, ecs::SparseArray<components::NetworkServer> &handlers)
    {
        for (auto &&[i, handler] : ecs::Zipper(handlers)) {
            (void)handler;

            while (this->_server->hasMessages()) {
                auto msg = this->_server->popMessage();
                logger::Logger::info("Processing message from: " + std::to_string(static_cast<int>(msg.getPacket().getOpcode())));
                network::Packet packet = msg.getPacket();
                network::Endpoint endpoint = msg.getEndpoint();
                enums::OpCode op = packet.getOpcode();

                if (this->_handlers.find(op) != this->_handlers.end()) {
                    this->_handlers[op](registry, this->_server, packet, endpoint);
                } else {
                    logger::Logger::warn("Unknown OpCode received: " + std::to_string(static_cast<int>(op)));
                }
            }
        }
    }

    auto NetworkReceiveSystem::handleConnect(ecs::Registry &registry, std::shared_ptr<network::Server> server, network::Packet &, network::Endpoint &endpoint) -> void
    {
        logger::Logger::info("Client connecting from: " + endpoint.getAddress());

        auto playerEntity = registry.spawnEntity();
        uint32_t playerId = static_cast<uint32_t>(playerEntity.getID());

        // registry.addComponent(playerEntity, components::Position(100, 100));
        // registry.addComponent(playerEntity, components::Velocity(0, 0));
        // registry.addComponent(playerEntity, components::Controllable(5.0f));
        registry.addComponent(playerEntity, components::NetworkClient{endpoint, playerId});

        network::Packet response(enums::OpCode::CONNECT_ACK);
        response << playerId;

        server->sendTo(response, endpoint);
        logger::Logger::info("Player spawned with ID: " + std::to_string(playerId));
    }

    void NetworkReceiveSystem::handleDisconnect(ecs::Registry &registry, std::shared_ptr<network::Server>, network::Packet &, network::Endpoint &endpoint)
    {
        logger::Logger::info("Client disconnecting request from: " + endpoint.getAddress());

        auto &clients = registry.getComponents<components::NetworkClient>();

        for (size_t i = 0; i < clients.size(); i++) {
            if (clients[i].has_value()) {
                if (clients[i]->getEndpoint().getAddress() == endpoint.getAddress() && clients[i]->getEndpoint().getPort() == endpoint.getPort()) {
                    registry.killEntity(ecs::Entity(i));
                    logger::Logger::info("Player " + std::to_string(i) + " killed.");
                    return;
                }
            }
        }
    }

    void NetworkReceiveSystem::handlePing(ecs::Registry &, std::shared_ptr<network::Server> server, network::Packet &, network::Endpoint &endpoint)
    {
        network::Packet response(enums::OpCode::PONG);

        server->sendTo(response, endpoint);
    }
}
