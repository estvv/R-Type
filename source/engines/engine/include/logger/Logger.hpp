/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Logger
*/

#pragma once

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <regex>

#define MY_RESET "\033[0m"
#define MY_RED "\033[31m"
#define MY_GREEN "\033[32m"
#define MY_BLUE "\033[34m"
#define MY_ORANGE "\033[33m"
#define MY_GRAY "\033[90m"
#define MY_YELLOW "\033[93m"
#define MY_CYAN "\033[96m"
#define MY_MAGENTA "\033[95m"
#define MY_BOLD "\033[1m"
#define MY_UNDERLINE "\033[4m"

namespace engine::logger
{
    /**
     * @brief Logger class for logging messages with different severity levels
     */
    class Logger
    {
        public:
            /**
             * @brief Colorize a message
             *
             * @param msg Message to color
             * @param COLOR Color code
             * @return The colorized message
             */
            static auto coloring(const std::string &msg, const char *COLOR) -> std::string;

            /**
             * @brief Log a message with default level
             *
             * @param msg Message to log
             */
            static auto log(const std::string &msg) -> void;

            /**
             * @brief Log an info message
             *
             * @param msg Message to log
             */
            static auto info(const std::string &msg) -> void;

            /**
             * @brief Log a debug message
             *
             * @param msg Message to log
             */
            static auto debug(const std::string &msg) -> void;

            /**
             * @brief Log a warning message
             *
             * @param msg Message to log
             */
            static auto warn(const std::string &msg) -> void;

            /**
             * @brief Log an error message
             *
             * @param msg Message to log
             */
            static auto error(const std::string &msg) -> void;

            /**
             * @brief Set the log file
             *
             * @param filename Log file name
             */
            static auto setFile(const std::string &filename) -> void;

            template <typename T>
            static auto log(const T &obj) -> void;

            template <typename T>
            static auto info(const T &obj) -> void;

            template <typename T>
            static auto debug(const T &obj) -> void;

            template <typename T>
            static auto warn(const T &obj) -> void;

            template <typename T>
            static auto error(const T &obj) -> void;

        private:
            /**
             * @brief Get the current timestamp
             *
             * @return Current timestamp as string
             */
            static auto _getTimestamp(void) -> std::string;

            /**
             * @brief Write a log message to console and file
             *
             * @param level Log level
             * @param color Color code
             * @param msg Message to log
             */
            static auto _writeLog(const std::string &level, const char *color, const std::string &msg) -> void;

            /**
             * @brief Output file stream for logging
             */
            static std::ofstream _ofs;
    };

    /**
     * @brief Convert a class to string using stream operator
     *
     * @tparam T
     * @param value Class instance
     * @return String representation of the class
     */
    template <typename T>
    static auto toString(const T &value) -> std::string;
};

#include "Logger.tpp"
