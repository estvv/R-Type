/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ANetworkHandler
*/

#include "network/handlers/ANetworkHandler.hpp"

namespace engine::network::handlers
{
    template <uint16_t BufferSize>
    ANetworkHandler<BufferSize>::ANetworkHandler(unsigned short port) :
        _socket(this->_ioContext, Endpoint(asio::ip::udp::v4(), port)), _recvBuffer{}
    {
    }

    template <uint16_t BufferSize>
    ANetworkHandler<BufferSize>::ANetworkHandler(const std::string &host, const std::string &port) :
        _socket(this->_ioContext), _recvBuffer{}
    {
        (void)host;
        (void)port;
    }

    template <uint16_t BufferSize>
    auto ANetworkHandler<BufferSize>::hasMessages(void) const -> bool
    {
        std::lock_guard<std::mutex> lock(this->_queueMutex.getInstance());

        return !this->_incomingPackets.empty();
    }

    template <uint16_t BufferSize>
    auto ANetworkHandler<BufferSize>::popMessage(void) -> NetworkData
    {
        std::lock_guard<std::mutex> lock(this->_queueMutex.getInstance());

        if (this->_incomingPackets.empty()) {
            throw std::runtime_error("Queue empty");
        }

        NetworkData msg = this->_incomingPackets.front();

        this->_incomingPackets.pop_front();
        return msg;
    }
}
