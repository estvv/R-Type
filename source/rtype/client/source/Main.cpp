/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Main
*/

#include "arguments/ArgumentParser.hpp"
#include "core/ClientApplication.hpp"
#include "logger/Logger.hpp"

client::core::ClientApplication *g_clientApp = nullptr;

void signalHandler([[maybe_unused]] int signum)
{
    if (g_clientApp) {
        std::cout << "\nStopping client...\n";
        g_clientApp->stop();
    }
}

auto main(int ac, char **av) -> int
{
    try {
        engine::arguments::ArgumentParser parser("R-Type Client", "R-Type Game Client Application");

        parser.addArgument("-h", "--host", "Server address to connect to")
            .addArgument("-p", "--port", "Port number to connect to")
            .addArgument("-c", "--config", "Path to the config file")
            .addArgument("-d", "--dev", "Enable developer mode", std::string("false"));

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

        engine::logger::Logger::setFile("logs/client.log");
        bool isDevMode = true;

        if (std::any_cast<std::string>(parser.getArgumentValue("-d")) != "true") {
            isDevMode = false;
        }

        client::core::ClientApplication app(std::any_cast<std::string>(parser.getArgumentValue("-h")), std::any_cast<std::string>(parser.getArgumentValue("-p")), isDevMode);

        g_clientApp = &app;
        std::signal(SIGINT, signalHandler);
        std::signal(SIGTERM, signalHandler);

        app.init(std::any_cast<std::string>(parser.getArgument("-c").getValue()));
        app.run();
    } catch (const std::exception &e) {
        engine::logger::Logger::error("Error: " + engine::logger::Logger::coloring(e.what(), MY_RED));
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
