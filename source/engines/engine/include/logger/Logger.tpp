/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Logger
*/

#pragma once

#include "logger/Logger.hpp"

#include <iostream>
#include <sstream>
#include <string>

namespace engine::logger
{
    template <typename T>
    static auto toString(const T &value) -> std::string
    {
        std::ostringstream oss;
        oss << value;
        return oss.str();
    }

    template <typename T>
    auto Logger::log(const T &obj) -> void
    {
        Logger::log(toString(obj));
    }

    template <typename T>
    auto Logger::info(const T &obj) -> void
    {
        Logger::info(toString(obj));
    }

    template <typename T>
    auto Logger::debug(const T &obj) -> void
    {
        Logger::debug(toString(obj));
    }

    template <typename T>
    auto Logger::warn(const T &obj) -> void
    {
        Logger::warn(toString(obj));
    }

    template <typename T>
    auto Logger::error(const T &obj) -> void
    {
        Logger::error(toString(obj));
    }
}
