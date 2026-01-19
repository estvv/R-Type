/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Main
*/

#include "arguments/ArgumentParser.hpp"
#include "core/ServerApplication.hpp"
#include "logger/Logger.hpp"

using namespace server;

core::ServerApplication *g_serverApp = nullptr;

void signalHandler([[maybe_unused]] int signum)
{
    if (g_serverApp) {
        std::cout << "\nStopping server...\n";
        g_serverApp->stop();
    }
}

auto main(int ac, char **av) -> int
{
    try {
        engine::arguments::ArgumentParser parser("R-Type Server", "R-Type Game Server Application");

        parser.addArgument("-p", "--port", "Port number to connect to").addArgument("-c", "--config", "Path to the configuration file");

        try {
            parser.parseArguments(ac, av);
        } catch (engine::errors::MissingArgumentError &e) {
            engine::logger::Logger::error("Error: " + engine::logger::Logger::coloring(e.what(), MY_RED));
            parser.printHelp();
            return 84;
        }

        if (parser.getHelp()) {
            parser.printHelp();
            return 0;
        }

        engine::logger::Logger::setFile("logs/server.log");
        core::ServerApplication app(std::any_cast<std::string>(parser.getArgumentValue("-p")));

        g_serverApp = &app;
        std::signal(SIGINT, signalHandler);
        std::signal(SIGTERM, signalHandler);

        app.init(std::any_cast<std::string>(parser.getArgumentValue("-c")));
        app.run();
    } catch (const std::exception &e) {
        engine::logger::Logger::error("Error: " + engine::logger::Logger::coloring(e.what(), MY_RED));
        return 84;
    }
    return 0;
}
