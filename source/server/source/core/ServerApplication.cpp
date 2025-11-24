/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ServerApplication
*/

#include "core/ServerApplication.hpp"

namespace core
{
    ServerApplication::ServerApplication(const std::string &port) :
        _isRunning(true)
    {
        this->_server = std::make_shared<network::Server>(std::stoi(port));
    }

    auto ServerApplication::run(void) -> void
    {
        while (this->_isRunning) {
            while (this->_server->hasMessages()) {
                auto msg = this->_server->popMessage();

                if (msg.packet.getOpcode() == network::Opcode::PING) {
                    std::cout << "Ping received from client!" << "\n";

                    network::Packet response(network::Opcode::PONG);
                    this->_server->sendTo(response, msg.endpoint);
                }
            }
        }
    }
}
