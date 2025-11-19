/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Logger
*/

#include "logger/Logger.hpp"

namespace common::logger
{
    std::ofstream Logger::_ofs;

    auto Logger::coloring(const std::string &msg, const char *COLOR) -> const std::string
    {
        return std::string(COLOR) + msg + MY_RESET;
    }

    auto Logger::getTimestamp(void) -> std::string
    {
        std::ostringstream oss;
        std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());

        oss << "[" << std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S") << "]\t";
        return oss.str();
    }

    auto Logger::log(const std::string &msg) -> void
    {
        writeLog("[LOG]", MY_GRAY, msg);
    }

    auto Logger::info(const std::string &msg) -> void
    {
        writeLog("[INFO]", MY_GREEN, msg);
    }

    auto Logger::debug(const std::string &msg) -> void
    {
        writeLog("[DEBUG]", MY_BLUE, msg);
    }

    auto Logger::warn(const std::string &msg) -> void
    {
        writeLog("[WARN]", MY_ORANGE, msg);
    }

    auto Logger::error(const std::string &msg) -> void
    {
        std::string output = getTimestamp() + "[ERROR]\t" + msg;

        if (_ofs.is_open())
            _ofs << output << "\n";
        std::cerr << coloring(getTimestamp(), MY_GRAY) << coloring("[ERROR]", MY_RED) << "\t" << msg << "\n";
    }

    auto Logger::setFile(const std::string &filename) -> void
    {
        if (_ofs.is_open())
            _ofs.close();

        std::ios_base::openmode mode = std::ios::trunc;

        if (filename != "") {
            _ofs.open(filename, mode);
        } else {
            _ofs.open("./logs/default.log", mode);
        }
    }

    auto Logger::writeLog(const std::string &level, const char *color, const std::string &msg) -> void
    {
        std::string output = getTimestamp() + level + "\t" + msg;

        if (_ofs.is_open()) {
            _ofs << output << "\n";
        }
        std::cout << coloring(getTimestamp(), MY_GRAY) << coloring(level, color) << "\t" << msg << "\n";
    }
}
