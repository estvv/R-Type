/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Main
*/

#include <iostream>
#include <memory>

<<<<<<< HEAD
#include "arguments/ArgumentParser.hpp"
=======
>>>>>>> develop
#include "enums/Key.hpp"
#include "renderer/Asset.hpp"
#include "renderer/raylib/RaylibAudio.hpp"
#include "renderer/raylib/RaylibGraphic.hpp"
#include "renderer/raylib/RaylibInput.hpp"
#include "renderer/raylib/textures/RaylibTextureFactory.hpp"

#define W_WIDTH 1280
#define W_HEIGHT 720

#define T_X 100
#define T_Y 100
#define T_WIDTH 64
#define T_HEIGHT 64

#define MAX_FPS 60
<<<<<<< HEAD

using namespace common::arguments;
using namespace common::errors;

auto main(int ac, char **av) -> int
{
    // ArgumentParser parser("raytracer");

    // parser.addArgument("-i", "--input", "Filepath to the input cfg file.", std::string(""))
    //       .addArgument("-o", "--output", "Filepath output to the input cfg file.", std::string(""))
    //       .addArgument("-g", "--graph", "Boolean to graphical mode.", std::string("true"));

    // try {
    //     parser.parseArguments(ac, av);
    // } catch (MissingAttributeError &e) {
    //     parser.printHelp();
    //     return 84;
    // }

    // if (parser.getHelp()) {
    //     parser.printHelp();
    //     return 0;
    // }

    (void)ac;
    (void)av;

=======

auto main(int ac, char **av) -> int
{
    (void)ac;
    (void)av;

>>>>>>> develop
    try {
        auto graphic = std::make_unique<renderer::raylib::RaylibGraphic>();
        auto input = std::make_unique<renderer::raylib::RaylibInput>();
        auto textures = std::make_unique<renderer::raylib::textures::RaylibTextureFactory>();

        graphic->initWindow(W_WIDTH, W_HEIGHT, "R-Type - Client");
        graphic->setFPS(MAX_FPS);

        renderer::Asset playerAsset("PLAYER", "./assets/r-typesheet1.gif");

        auto playerTexture = textures->createTexture(playerAsset);

        while (graphic->windowIsOpen()) {
            if (input->isKeyPressed(enums::Key::ESCAPE)) {
                graphic->closeWindow();
            }

            graphic->beginDrawing();
            graphic->clearBackground(0);

            if (playerTexture) {
                graphic->drawTexture(*playerTexture, T_X, T_Y, T_WIDTH, T_HEIGHT);
            }

            graphic->endDrawing();
        }
    } catch (const std::exception &e) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
