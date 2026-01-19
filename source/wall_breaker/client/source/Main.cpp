/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** Main
*/

#include <exception>
#include <iostream>
#include "wall_breaker/WallBreakerGame.hpp"

auto main(void) -> int
{
    try {
        wall_breaker::WallBreakerGame game;

        game.init();
        game.run();
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
