/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Errors
*/

#pragma once

#include <stdexcept>
#include <string>

namespace engine::errors
{
    class ArgumentError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Argument Error object
             *
             * @param msg Error message
             */
            ArgumentError(const std::string &msg);
    };

    class MissingArgumentError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Missing Argument Error object
             *
             * @param msg Error message
             */
            MissingArgumentError(const std::string &msg);
    };

    class MissingArgumentValueError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Missing Argument Value Error object
             *
             * @param msg Error message
             */
            MissingArgumentValueError(const std::string &msg);
    };

    class DuplicateArgumentError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Duplicate Argument Error object
             *
             * @param msg Error message
             */
            DuplicateArgumentError(const std::string &msg);
    };

    class ArgumentTypeError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Argument Type Error object
             *
             * @param flag Argument flag
             * @param expected_type Expected type name
             */
            ArgumentTypeError(const std::string &flag, const std::string &expected_type);
    };

    class UnknownArgument : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Unknown Argument object
             *
             * @param msg Error message
             */
            UnknownArgument(const std::string &msg);
    };

    class ServerError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Server Error object
             *
             * @param msg Error message
             */
            ServerError(const std::string &msg);
    };

    class ParsingError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Parsing Error object
             *
             * @param msg Error message
             */
            ParsingError(const std::string &msg);
    };

    class FileNotFound : public ParsingError
    {
        public:
            /**
             * @brief Construct a new File Not Found object
             *
             * @param filepath Path to the file that was not found
             */
            FileNotFound(const std::string &filepath);
    };

    class ConfigError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Config Error object
             *
             * @param msg Error message
             */
            ConfigError(const std::string &msg);
    };

    class MissingAttributeError : public ParsingError
    {
        public:
            /**
             * @brief Construct a new Missing Attribute Error object
             *
             * @param attribute Name of the missing attribute
             */
            MissingAttributeError(const std::string &attribute);
    };

    class BadTypeError : public ParsingError
    {
        public:
            /**
             * @brief Construct a new Bad Type Error object
             *
             * @param attribute Name of the attribute with bad type
             * @param expectedType Expected type name
             */
            BadTypeError(const std::string &attribute, const std::string &expectedType);
    };

    class NetworkError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Network Error object
             *
             * @param msg Error message
             */
            NetworkError(const std::string &msg);
    };

    class PacketError : public NetworkError
    {
        public:
            /**
             * @brief Construct a new Packet Error object
             *
             * @param msg Error message
             */
            PacketError(const std::string &msg);
    };

    class EntityCreationError : public std::runtime_error
    {
        public:
            /**
             * @brief Construct a new Entity Creation Error object
             *
             * @param msg Error message
             */
            EntityCreationError(const std::string &msg);
    };
}
