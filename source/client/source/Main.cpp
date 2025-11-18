/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Main
*/

#include <iostream>
#include <memory>

#include "enums/Key.hpp"
#include "renderer/Asset.hpp"
#include "renderer/raylib/RaylibAudio.hpp"
#include "renderer/raylib/RaylibGraphic.hpp"
#include "renderer/raylib/RaylibInput.hpp"
#include "renderer/raylib/textures/RaylibTextureFactory.hpp"

auto main(int ac, char **av) -> int
{
    (void)ac;
    (void)av;

    try {
        auto graphic = std::make_unique<renderer::raylib::RaylibGraphic>();
        auto input = std::make_unique<renderer::raylib::RaylibInput>();
        auto textures = std::make_unique<renderer::raylib::textures::RaylibTextureFactory>();

        graphic->initWindow(1280, 720, "R-Type - Client");
        graphic->setFPS(60);

        renderer::Asset playerAsset("PLAYER", "./assets/r-typesheet1.gif");

        auto playerTexture = textures->createTexture(playerAsset);

        while (graphic->windowIsOpen()) {
            if (input->isKeyPressed(enums::inputs::Key::ESCAPE)) {
                graphic->closeWindow();
            }

            graphic->beginDrawing();
            graphic->clearBackground(0);

            if (playerTexture) {
                graphic->drawTexture(*playerTexture, 100, 100, 64, 64);
            }

            graphic->endDrawing();
        }
    } catch (const std::exception &e) {
        std::cerr << "Erreur fatale : " << e.what() << std::endl;
        return 84;
    }
    return 0;
}
