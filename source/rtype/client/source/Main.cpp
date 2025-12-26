/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Main
*/

#include "arguments/ArgumentParser.hpp"
#include "core/ClientApplication.hpp"
#include "logger/Logger.hpp"

auto main(int ac, char **av) -> int
{
    try {
        engine::arguments::ArgumentParser parser("R-Type Client", "R-Type Game Client Application");

        parser.addArgument("-h", "--host", "Server address to connect to")
            .addArgument("-p", "--port", "Port number to connect to")
            .addArgument("-c", "--config", "Path to the config file")
            .addArgument("-d", "--dev", "Enable developer mode", true);

        try {
            parser.parseArguments(ac, av);
        } catch (engine::errors::MissingAttributeError &) {
            parser.printHelp();
            return 84;
        }

        if (parser.getHelp()) {
            parser.printHelp();
            return 0;
        }

        client::core::ClientApplication app(std::any_cast<std::string>(parser.getArgument("-h").getValue()), std::any_cast<std::string>(parser.getArgument("-p").getValue()),
                                            std::any_cast<bool>(parser.getArgument("-d").getValue()));

        app.init(std::any_cast<std::string>(parser.getArgument("-c").getValue()));
        app.run();
    } catch (const std::exception &e) {
        engine::logger::Logger::error("Error: " + engine::logger::Logger::coloring(e.what(), MY_RED));
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
