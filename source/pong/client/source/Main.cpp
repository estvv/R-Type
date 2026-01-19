/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** Main
*/

#include "pong/PongGame.hpp"
#include <exception>
#include <iostream>

auto main(void) -> int
{
    try {
        pong::PongGame game;

        game.init();
        game.run();
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
