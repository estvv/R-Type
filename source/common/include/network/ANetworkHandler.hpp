/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ANetworkHandler
*/

#pragma once

#include <deque>
#include "utils/Mutex.hpp"
#include "utils/Thread.hpp"

#include "network/Context.hpp"
#include "network/Endpoint.hpp"
#include "network/Packet.hpp"
#include "network/Resolver.hpp"
#include "network/UDPSocket.hpp"

#include "network/INetworkHandler.hpp"

namespace network
{
    template <uint16_t BufferSize>
    class ANetworkHandler : public network::INetworkHandler
    {
        public:
            ANetworkHandler(unsigned short port);
            ANetworkHandler(const std::string &host, const std::string &port);

            auto hasMessages(void) const -> bool;

            auto popMessage(void) -> NetworkData;

        protected:
            Context                         _ioContext;
            UDPSocket                       _socket;
            utils::Thread                   _ioThread;
            mutable utils::Mutex            _queueMutex;
            std::deque<NetworkData>         _incomingPackets;
            std::array<uint8_t, BufferSize> _recvBuffer;
    };
}

#include "network/ANetworkHandler.tpp"
