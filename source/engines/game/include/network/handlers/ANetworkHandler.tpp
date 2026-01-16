/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ANetworkHandler
*/

#pragma once

#include "network/handlers/ANetworkHandler.hpp"

namespace game::network::handlers
{
    template <uint16_t BufferSize>
    ANetworkHandler<BufferSize>::ANetworkHandler(unsigned short port) :
        _socket(this->_ioContext, Endpoint(asio::ip::udp::v4(), port)), _reliabilityLayer(this->_socket), _reliabilityTimer(this->_ioContext.getInstance()), _recvBuffer{}
    {
        this->_startReliabilityLoop();
    }

    template <uint16_t BufferSize>
    ANetworkHandler<BufferSize>::ANetworkHandler(const std::string &host, const std::string &port) :
        _socket(this->_ioContext), _reliabilityLayer(this->_socket), _reliabilityTimer(this->_ioContext.getInstance()), _recvBuffer{}
    {
        (void)host;
        (void)port;
        this->_startReliabilityLoop();
    }

    template <uint16_t BufferSize>
    ANetworkHandler<BufferSize>::ANetworkHandler(Context &context) :
        _socket(context), _reliabilityLayer(this->_socket), _reliabilityTimer(context.getInstance()), _recvBuffer{}
    {
        this->_startReliabilityLoop();
    }

    template <uint16_t BufferSize>
    auto ANetworkHandler<BufferSize>::hasMessages(void) const -> bool
    {
        std::scoped_lock lock(this->_queueMutex.getInstance());

        return !this->_incomingPackets.empty();
    }

    template <uint16_t BufferSize>
    auto ANetworkHandler<BufferSize>::popMessage(void) -> NetworkData
    {
        std::scoped_lock lock(this->_queueMutex.getInstance());

        if (this->_incomingPackets.empty()) {
            throw std::runtime_error("Queue empty");
        }

        NetworkData msg = this->_incomingPackets.front();

        this->_incomingPackets.pop_front();
        return msg;
    }

    template <uint16_t BufferSize>
    auto ANetworkHandler<BufferSize>::getContext(void) -> Context &
    {
        return this->_ioContext;
    }

    template <uint16_t BufferSize>
    auto ANetworkHandler<BufferSize>::_startReliabilityLoop(void) -> void
    {
        this->_reliabilityTimer.expires_after(std::chrono::milliseconds(BATCH_MAX_DELAY_MS));
        this->_reliabilityTimer.async_wait([this](const std::error_code &ec) -> void {
            if (!ec) {
                this->_reliabilityLayer.update();
                this->_startReliabilityLoop();
            }
        });
    }
}
