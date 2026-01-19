/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Errors
*/

#include "errors/Errors.hpp"

namespace engine::errors
{
    ArgumentError::ArgumentError(const std::string &msg) :
        std::runtime_error("Argument Error: " + msg)
    {
    }

    MissingArgumentError::MissingArgumentError(const std::string &msg) :
        std::runtime_error("Missing argument: " + msg)
    {
    }

    MissingArgumentValueError::MissingArgumentValueError(const std::string &msg) :
        std::runtime_error("Missing argument value: " + msg)
    {
    }

    DuplicateArgumentError::DuplicateArgumentError(const std::string &msg) :
        std::runtime_error("Argument is duplicated: " + msg)
    {
    }

    ArgumentTypeError::ArgumentTypeError(const std::string &flag, const std::string &expected_type) :
        std::runtime_error("Argument type is false: " + flag + " / expected type: " + expected_type)
    {
    }

    UnknownArgument::UnknownArgument(const std::string &msg) :
        std::runtime_error("Unknown argument: " + msg)
    {
    }

    ServerError::ServerError(const std::string &msg) :
        std::runtime_error("Server error: " + msg)
    {
    }

    ParsingError::ParsingError(const std::string &msg) :
        std::runtime_error("ParsingError: " + msg)
    {
    }

    FileNotFound::FileNotFound(const std::string &filepath) :
        ParsingError("File Not Found: " + filepath)
    {
    }

    ConfigError::ConfigError(const std::string &msg) :
        std::runtime_error("Config Error: " + msg)
    {
    }

    MissingAttributeError::MissingAttributeError(const std::string &attribute) :
        ParsingError("Missing attribute: " + attribute)
    {
    }

    BadTypeError::BadTypeError(const std::string &attribute, const std::string &expectedType) :
        ParsingError("Bad type for attribute '" + attribute + "' (expected: " + expectedType + ").")
    {
    }

    NetworkError::NetworkError(const std::string &msg) :
        std::runtime_error("Network Error: " + msg)
    {
    }

    PacketError::PacketError(const std::string &msg) :
        NetworkError("Packet Error: " + msg)
    {
    }

    EntityCreationError::EntityCreationError(const std::string &msg) :
        std::runtime_error("Entity Creation Error: " + msg)
    {
    }
}
