/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Main
*/

#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>
#include "components/Position.hpp"
#include "components/Velocity.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

using namespace common::components;
using namespace ecs;

constexpr int MAX_TICK = 5;
constexpr int EXIT_ERROR = 84;
constexpr double VY = 0.5;
constexpr double PX = 5.0;
constexpr double PY = 5.0;

using namespace common::components;
using namespace ecs;

constexpr int MAX_TICK = 5;
constexpr int EXIT_ERROR = 84;
constexpr double VY = 0.5;
constexpr double PX = 5.0;
constexpr double PY = 5.0;

static auto movementSystem([[maybe_unused]] Registry &r, SparseArray<Position> &positions, SparseArray<Velocity> &velocities) -> void
{
    const auto N = std::min(positions.size(), velocities.size());

    for (std::size_t i = 0; i < N; ++i) {
        auto &pos_opt = positions[i];
        auto &vel_opt = velocities[i];

        if (pos_opt && vel_opt) {
            pos_opt->setX(pos_opt->getX() + vel_opt->getVx());
            pos_opt->setY(pos_opt->getY() + vel_opt->getVy());
        }
    }
}

static auto simpleLoggingSystem([[maybe_unused]] Registry &r, SparseArray<Position> &positions, SparseArray<Velocity> &velocities) -> void
{
    const auto N = std::min(positions.size(), velocities.size());

    for (std::size_t i = 0; i < N; ++i) {
        const auto &pos = positions[i];
        const auto &vel = velocities[i];

        if (pos && vel) {
            std::cout << i << ": Position = { " << pos->getX() << ", " << pos->getY() << " } , Velocity = { " << vel->getVx() << ", " << vel->getVy() << " }" << "\n";
        }
    }
}

static auto zipperLoggingSystem([[maybe_unused]] Registry &r, SparseArray<Position> &positions, SparseArray<Velocity> &velocities) -> void
{
    for (auto &&[i, pos, vel] : Zipper(positions, velocities)) {
        std::cout << i << ": Position = { " << pos.getX() << ", " << pos.getY() << " } , Velocity = { " << vel.getVx() << ", " << vel.getVy() << " }" << "\n";
    }
}

auto main(void) -> int
{
    Registry r;

    try {
        r.registerComponent<Position>();
        r.registerComponent<Velocity>();
    } catch (const std::exception &e) {
        std::cerr << "Error registering component: " << e.what() << "\n";
        return EXIT_ERROR;
    }

    auto e1 = r.spawnEntity();
    auto e2 = r.spawnEntity();

    try {
        r.addComponent<Position>(e1, Position(0.0, 0.0));
        r.addComponent<Velocity>(e1, Velocity(1.0, VY));
        r.addComponent<Position>(e2, Position(PX, PY));
    } catch (const std::exception &e) {
        std::cerr << "Error adding component: " << e.what() << "\n";
        return EXIT_ERROR;
    }

    r.addSystem<Position, Velocity>(movementSystem);
    r.addSystem<Position, Velocity>(zipperLoggingSystem);
    r.addSystem<Position, Velocity>(simpleLoggingSystem);

    for (int tick = 0; tick < MAX_TICK; tick++) {
        std::cout << "--- tick " << tick << " ---\n";
        r.runSystems();
    }

    r.killEntity(e1);

    std::cout << "After killing e1:\n";
    r.runSystems();

    return 0;
}

//! Pour mieux comprendre regardez ça https://www.youtube.com/watch?v=Fv8oj8EdssY
