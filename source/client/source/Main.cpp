/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Main
*/

#include "core/Application.hpp"
#include "logger/Logger.hpp"

auto main(int ac, char **av) -> int
{
    try {
        core::Application app(ac, av);

        app.run();
    } catch (const std::exception &e) {
        common::logger::Logger::error("Error: " + common::logger::Logger::coloring(e.what(), MY_RED));
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
