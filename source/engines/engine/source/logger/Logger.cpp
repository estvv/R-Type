/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Logger
*/

#include "logger/Logger.hpp"
#include <filesystem>
#include <regex>

namespace engine::logger
{
    std::ofstream Logger::_ofs;

    auto Logger::coloring(const std::string &msg, const char *COLOR) -> std::string
    {
        return std::string(COLOR) + msg + MY_RESET;
    }

    static auto stripColor(const std::string &msg) -> std::string
    {
        std::regex color_regex("\033\[[0-9;]*m");
        return std::regex_replace(msg, color_regex, "");
    }

    auto Logger::_getTimestamp(void) -> std::string
    {
        std::ostringstream oss;
        std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());

        oss << "[" << std::put_time(std::localtime(&now), "%Y-%m-%d %H:%M:%S") << "]\t";
        return oss.str();
    }

    auto Logger::log(const std::string &msg) -> void
    {
        _writeLog("[LOG]", MY_GRAY, msg);
    }

    auto Logger::info(const std::string &msg) -> void
    {
        _writeLog("[INFO]", MY_GREEN, msg);
    }

    auto Logger::debug(const std::string &msg) -> void
    {
        _writeLog("[DEBUG]", MY_BLUE, msg);
    }

    auto Logger::warn(const std::string &msg) -> void
    {
        _writeLog("[WARN]", MY_ORANGE, msg);
    }

    auto Logger::error(const std::string &msg) -> void
    {
        std::string output = _getTimestamp() + "[ERROR]\t" + stripColor(msg);

        if (_ofs.is_open()) {
            _ofs << output << std::endl; // NOLINT(performance-avoid-endl)
        }
        std::cerr << coloring(_getTimestamp(), MY_GRAY) << coloring("[ERROR]", MY_RED) << "\t" << msg << "\n";
    }

    auto Logger::setFile(const std::string &filename) -> void
    {
        if (_ofs.is_open()) {
            _ofs.close();
        }

        std::string targetFile = filename.empty() ? "logs/default.log" : filename;
        std::filesystem::path path(targetFile);

        if (path.has_parent_path()) {
            std::filesystem::create_directories(path.parent_path());
        }

        std::ios_base::openmode mode = std::ios::trunc;
        _ofs.open(targetFile, mode);
    }

    auto Logger::_writeLog(const std::string &level, const char *color, const std::string &msg) -> void
    {
        std::string output = _getTimestamp() + level + "\t" + stripColor(msg);

        if (_ofs.is_open()) {
            _ofs << output << std::endl; // NOLINT(performance-avoid-endl)
        }
        std::cout << coloring(_getTimestamp(), MY_GRAY) << coloring(level, color) << "\t" << msg << "\n";
    }
}
