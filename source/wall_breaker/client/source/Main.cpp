/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** Main
*/

#include "WallBreakerGame.hpp"
#include <exception>
#include <iostream>

int main()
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
