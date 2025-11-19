/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** NetworkError
*/

#pragma once

#include <stdexcept>
#include <string>

namespace common::network
{
    class NetworkError : public std::runtime_error
    {
        public:
            explicit NetworkError(const std::string &msg) :
                std::runtime_error("Network Error: " + msg)
            {
            }
    };

    class PacketError : public NetworkError
    {
        public:
            explicit PacketError(const std::string &msg) :
                NetworkError("Packet Error: " + msg)
            {
            }
    };
}
