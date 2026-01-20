/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientLogic
*/

#include "logic/ClientLogic.hpp"

namespace client::logic
{
    static uint32_t g_myNetworkId = 0;
    static uint32_t g_myPlayerNetworkId = 0;
    static bool g_isReady = false;
    static int g_currentScene = 10;
    static int g_targetScene = 11;
    static std::string g_pendingLobbyName;

    static auto saveConfig(const nlohmann::json &config) -> void
    {
        std::ofstream file("config/client-config.json");

        if (file.is_open()) {
            file << config.dump(4);
            file.close();
        }
    }

    static auto updateSettingsText(game::core::GameEngine &gameEngine, nlohmann::json config) -> void
    {
        auto &registry = gameEngine.getEngine()->getRegistry();
        auto &texts = registry.getComponents<engine::components::Text>();
        auto &inputs = registry.getComponents<graphic::components::TextInput>();
        auto &menuIds = registry.getComponents<graphic::components::MenuID>();

        std::string currentLayout = config.value("keyboard", "QWERTY");

        for (auto &&[i, menuId] : engine::ecs::Zipper(menuIds)) {
            uint32_t id = menuId.getID();

            if (id == 1 && texts[i]) {
                texts[i]->setText("Keyboard: " + currentLayout);
            }

            if (inputs[i] && ACTIONS.find(static_cast<int>(id)) != ACTIONS.end()) {
                std::string keyVal = config.contains("keybinds") ? config["keybinds"].value(ACTIONS[static_cast<int>(id)], "") : "";

                if (!keyVal.empty()) {
                    inputs[i]->setValue(keyVal);

                    if (texts[i]) {
                        texts[i]->setText(keyVal);
                    }
                } else if (texts[i] && inputs[i]->getValue().empty()) {
                    inputs[i]->setValue(texts[i]->getText());
                }
            }
        }
    }

    auto onNetworkConnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendNetworkConnect(handler, event);
        }
    }

    auto onNetworkConnectAck(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &, const rtype::events::NetworkConnectAckEvent &event,
                             const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void
    {
        rtype::logic::displayEvent(event);

        g_myNetworkId = event.getNetworkId();

        sceneManager->changeScene(g_targetScene, true);
        g_currentScene = g_targetScene;

        if (g_targetScene == 11) {
            engine->getEngine()->publish<rtype::events::LobbyFetchEvent>({rtype::enums::EventOrigin::LOCAL, game::network::Endpoint{}});
        } else if (g_targetScene == 17) {
            engine->getEngine()->publish<rtype::events::LeaderboardFetchEvent>({rtype::enums::EventOrigin::LOCAL, game::network::Endpoint{}});
        }
    }

    auto onNetworkDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkDisconnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendNetworkDisconnect(handler, event);
            handler->resetConnection();
        }

        rtype::logic::displayEvent(event);
    }

    auto onNetworkPing(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPingEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            engine->getEngine()->publish<rtype::events::NetworkPongEvent>({rtype::enums::EventOrigin::LOCAL, event.getSender(), event.getValue()});
        } else {
            client::protocol::handleSendNetworkPing(handler, event);
        }
    }

    auto onNetworkPong(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPongEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendNetworkPong(handler, event);
        }
    }

    auto onLobbyFetch(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyFetchEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyFetch(handler, event);
        }
    }

    auto onLeaderboardFetch(const std::shared_ptr<Handler> &handler, const rtype::events::LeaderboardFetchEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLeaderboardFetch(handler, event);
        }
    }

    auto onLeaderboardData(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::LeaderboardDataEvent &event) -> void
    {
        if (g_currentScene != 17) {
            return;
        }

        auto &registry = engine->getEngine()->getRegistry();
        const std::array<int, 5> columnX = {290, 460, 990, 1290, 1570};
        int yPos = 260 + ((event.getRank() - 1) * 60);
        std::string winRate = client::utils::formatFloat(event.getWinRate()) + "%";
        std::string accuracy = client::utils::formatFloat(event.getAccuracy()) + "%";
        std::string ratio = std::to_string(event.getGamesWon()) + " / " + std::to_string(event.getGamesLost()) + " (" + std::to_string(event.getGamesPlayed()) + ")";
        std::array<std::string, 5> columnContent = {"#" + std::to_string(event.getRank()), event.getPlayerName(), winRate, accuracy, ratio};

        auto &netIds = registry.getComponents<game::components::NetworkID>();
        auto &types = registry.getComponents<rtype::components::Type>();
        auto &texts = registry.getComponents<engine::components::Text>();
        auto &positions = registry.getComponents<engine::components::Position>();

        for (int col = 0; col < 5; ++col) {
            uint32_t uniqueCellId = static_cast<uint32_t>((event.getRank() * 100) + col);
            engine::ecs::Entity cellEntity = engine::ecs::Entity(std::numeric_limits<std::size_t>::max());

            for (auto &&[i, netId, type] : engine::ecs::Zipper(netIds, types)) {
                if (type.getType() == 106 && netId.getID() == uniqueCellId) {
                    cellEntity = engine::ecs::Entity(i);
                    break;
                }
            }

            if (!registry.isValidEntity(cellEntity)) {
                cellEntity = engine->spawnEntity("LEADERBOARD_SLOT");

                if (cellEntity < netIds.size() && netIds[cellEntity]) {
                    netIds[cellEntity]->setID(uniqueCellId);
                }

                if (cellEntity < positions.size() && positions[cellEntity]) {
                    positions[cellEntity]->setX(static_cast<int16_t>(columnX[col]));
                    positions[cellEntity]->setY(static_cast<int16_t>(yPos));
                }
            }

            if (cellEntity < texts.size() && texts[cellEntity]) {
                texts[cellEntity]->setText(columnContent[col]);

                if (col == 2) {
                    if (event.getWinRate() >= 75.0F) {
                        texts[cellEntity]->setColor({0, 255, 0, 255});
                    } else if (event.getWinRate() >= 50.0F) {
                        texts[cellEntity]->setColor({255, 255, 0, 255});
                    } else {
                        texts[cellEntity]->setColor({255, 0, 0, 255});
                    }
                } else {
                    texts[cellEntity]->setColor({255, 255, 255, 255});
                }
            }
        }
    }

    auto onLobbyData(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::LobbyDataEvent &event) -> void
    {
        if (g_currentScene != 11) {
            return;
        }

        auto &registry = engine->getEngine()->getRegistry();
        auto &texts = registry.getComponents<engine::components::Text>();
        auto &types = registry.getComponents<rtype::components::Type>();
        auto &netIds = registry.getComponents<game::components::NetworkID>();
        auto &rects = registry.getComponents<engine::components::Rectangle>();

        engine::ecs::Entity slotEntity = engine::ecs::Entity(std::numeric_limits<std::size_t>::max());

        for (auto &&[i, netId, type] : engine::ecs::Zipper(netIds, types)) {
            if (type.getType() == 105 && netId.getID() == event.getLobbyId()) {
                slotEntity = engine::ecs::Entity(i);

                break;
            }
        }

        if (!registry.isValidEntity(slotEntity)) {
            std::size_t slotCount = 0;

            for (auto &&[_, type] : engine::ecs::Zipper(types)) {
                if (type.getType() == 105) {
                    slotCount++;
                }
            }

            slotEntity = engine->spawnEntity("LOBBY_PLAYER_SLOT");
            netIds[slotEntity]->setID(event.getLobbyId());

            registry.addComponent(slotEntity, graphic::components::Clickable("JOIN_LOBBY " + std::to_string(event.getLobbyId())));

            auto &positions = registry.getComponents<engine::components::Position>();

            if (slotEntity < positions.size() && positions[slotEntity]) {
                positions[slotEntity]->setX(static_cast<int16_t>(100 + ((slotCount % 3) * 585)));
                positions[slotEntity]->setY(static_cast<int16_t>(300 + ((slotCount / 3) * 120)));
            }

            if (rects[slotEntity]) {
                rects[slotEntity]->setColor(engine::math::ColorRGBA(0, 0, 0, 150));
            }
        }

        texts[slotEntity]->setText("[" + std::to_string(event.getCurrentPlayers()) + "/4] " + event.getName());
    }

    auto onLobbyCreate(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyCreate(handler, event);
        }
    }

    auto onLobbyCreateAck(const std::shared_ptr<Handler> &, const rtype::events::LobbyCreateAckEvent &event) -> void
    {
        rtype::logic::displayEvent(event);
    }

    auto onLobbyDelete(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyDeleteEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyDelete(handler, event);
        }
    }

    auto onLobbyJoin(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyJoin(handler, event);
        }
    }

    auto onLobbyJoinAck(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &, const rtype::events::LobbyJoinAckEvent &event,
                        const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getStatus() == 0) {
            engine::logger::Logger::info("Lobby Join Success: Moving to Lobby Room");

            sceneManager->changeScene(13, true);
            g_currentScene = 13;

            auto &registry = engine->getEngine()->getRegistry();
            auto &textComps = registry.getComponents<engine::components::Text>();
            auto &idComps = registry.getComponents<graphic::components::MenuID>();

            for (auto &&[_, txt, menuId] : engine::ecs::Zipper(textComps, idComps)) {
                if (menuId.getID() == 3) {
                    txt.setText(g_pendingLobbyName);
                    break;
                }
            }
        }
    }

    auto onLobbyLeave(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyLeaveEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyLeave(handler, event);
        }
    }

    auto onLobbyPlayer(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::LobbyPlayerEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        auto &registry = engine->getEngine()->getRegistry();
        auto &texts = registry.getComponents<engine::components::Text>();
        auto &types = registry.getComponents<rtype::components::Type>();
        auto &netIds = registry.getComponents<game::components::NetworkID>();
        auto &rects = registry.getComponents<engine::components::Rectangle>();

        engine::ecs::Entity slotEntity = engine::ecs::Entity(std::numeric_limits<std::size_t>::max());

        for (auto &&[i, netId, type] : engine::ecs::Zipper(netIds, types)) {
            if (type.getType() == 105 && netId.getID() == event.getNetworkId()) {
                slotEntity = engine::ecs::Entity(i);

                break;
            }
        }

        if (event.getStatus() == rtype::enums::LobbyPlayerStatus::LEFT) {
            if (registry.isValidEntity(slotEntity)) {
                registry.killEntity(slotEntity);

                return;
            }
        }

        if (!registry.isValidEntity(slotEntity)) {
            std::size_t slotCount = 0;

            for (auto &&[i, type] : engine::ecs::Zipper(types)) {
                if (type.getType() == 105) {
                    slotCount++;
                }
            }

            slotEntity = engine->spawnEntity("LOBBY_PLAYER_SLOT");
            netIds[slotEntity]->setID(event.getNetworkId());

            auto &positions = registry.getComponents<engine::components::Position>();
            positions[slotEntity]->setX(710);
            positions[slotEntity]->setY(static_cast<int16_t>(300 + (slotCount * 90)));
        }

        texts[slotEntity]->setText(event.getNetworkId() == g_myNetworkId ? event.getUsername() + " (Me)" : event.getUsername());

        if (slotEntity < rects.size() && rects[slotEntity]) {
            if (event.getStatus() == rtype::enums::LobbyPlayerStatus::READY) {
                rects[slotEntity]->setColor(engine::math::ColorRGBA(60, 175, 95, 255));
            } else {
                rects[slotEntity]->setColor(engine::math::ColorRGBA(240, 60, 60, 255));
            }
        }
    }

    auto onLobbyReady(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyReadyEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyReady(handler, event);
        }

        auto &registry = engine->getEngine()->getRegistry();
        auto &netIds = registry.getComponents<game::components::NetworkID>();
        auto &types = registry.getComponents<rtype::components::Type>();
        auto &rects = registry.getComponents<engine::components::Rectangle>();

        for (auto &&[i, netId, type, rect] : engine::ecs::Zipper(netIds, types, rects)) {
            if (type.getType() == 105 && netId.getID() == event.getNetworkId()) {
                if (event.getIsReady()) {
                    rect.setColor(engine::math::ColorRGBA(60, 175, 95, 255));
                } else {
                    rect.setColor(engine::math::ColorRGBA(240, 60, 60, 255));
                }

                break;
            }
        }
    }

    auto onLobbyMessage(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyMessageEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendLobbyMessage(handler, event);
            return;
        }

        if (g_currentScene != 13) {
            return;
        }

        auto &registry = engine->getEngine()->getRegistry();
        auto &types = registry.getComponents<rtype::components::Type>();
        auto &positions = registry.getComponents<engine::components::Position>();
        std::vector<engine::ecs::Entity> toKill;

        for (auto &&[i, type, pos] : engine::ecs::Zipper(types, positions)) {
            if (type.getType() == 110) {
                pos.setY(static_cast<int16_t>(pos.getY() - 30));

                if (pos.getY() < 260) {
                    toKill.emplace_back(i);
                }
            }
        }

        for (auto e : toKill) {
            registry.killEntity(e);
        }

        std::string senderName = "Unknown";
        auto &netIds = registry.getComponents<game::components::NetworkID>();
        auto &texts = registry.getComponents<engine::components::Text>();

        for (auto &&[_, type, netId, txt] : engine::ecs::Zipper(types, netIds, texts)) {
            if (type.getType() == 105 && netId.getID() == event.getSenderNetworkId()) {
                senderName = txt.getText();
                size_t pos = senderName.find(" (Me)");

                if (pos != std::string::npos) {
                    senderName = senderName.substr(0, pos);
                }

                break;
            }
        }

        auto newEntity = registry.spawnEntity();
        registry.addComponent(newEntity, rtype::components::Type(110));
        registry.addComponent(newEntity, engine::components::Position(1300, 875));
        registry.addComponent(newEntity, engine::components::Text(senderName + ": " + event.getMessage(), 20, {255, 255, 255, 255}));
    }

    auto onGameAssignId(const rtype::events::GameAssignIdEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            g_myPlayerNetworkId = event.getPlayerNetworkId();
        }
    }

    auto onGameStart(const rtype::events::GameStartEvent &event, const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            sceneManager->changeScene(event.getMapId(), true);
            g_currentScene = event.getMapId();
            g_isReady = false;
        }
    }

    auto onGameUpdateMetadata(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameUpdateMetadataEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = rtype::logic::findEntityByNetworkID(registry, event.getNetworkId());

            auto &texts = registry.getComponents<engine::components::Text>();
            if (entity < texts.size() && texts[entity]) {
                texts[entity]->setText(event.getUsername());
            }

            auto &lives = registry.getComponents<rtype::components::Life>();
            if (entity < lives.size() && lives[entity]) {
                lives[entity]->setHealth(event.getLife());
            }

            auto &stats = registry.getComponents<rtype::components::PlayerStats>();

            if (entity < stats.size() && stats[entity]) {
                stats[entity]->bulletsHit = static_cast<int>(event.getScore());
                stats[entity]->username = event.getUsername();
            }

            auto &latencies = registry.getComponents<rtype::components::Latency>();
            if (entity < latencies.size() && latencies[entity]) {
                latencies[entity]->setLatency(event.getLatency());
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Client Logic: Failed to update metadata: " + std::string(e.what()));
        }
    }

    auto onGameUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameUpdateScrollEvent &event) -> void
    {
        auto &scrolls = engine->getEngine()->getRegistry().getComponents<engine::components::Scroll>();

        for (auto &scroll : scrolls) {
            if (scroll) {
                scroll->setSpeed(event.getSpeed());
                scroll->setOffset(event.getOffset());
            }
        }
    }

    auto onGameClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameClientActionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        client::protocol::handleSendGameClientAction(handler, event);

        if (event.getAction() != rtype::enums::GameAction::SHOOT) {
            rtype::logic::onMoveClientAction(engine, event);
        }
    }

    auto onGameFinished(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<rtype::managers::SceneManager> &sceneManager, const rtype::events::GameFinishedEvent &event)
        -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            if (event.getIsWin()) {
                engine->getEngine()->publish<rtype::events::GameSoundEvent>({rtype::enums::EventOrigin::LOCAL, rtype::enums::SoundType::WIN});
                sceneManager->changeScene(14, true);
                g_currentScene = 14;
            } else {
                engine->getEngine()->publish<rtype::events::GameSoundEvent>({rtype::enums::EventOrigin::LOCAL, rtype::enums::SoundType::LOSE});
                sceneManager->changeScene(15, true);
                g_currentScene = 15;
            }
        }
    }

    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntitySpawnEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntitySpawn(engine, event);

        if (event.getNetworkId() != g_myPlayerNetworkId) {
            auto &registry = engine->getEngine()->getRegistry();
            auto &animations = registry.getComponents<graphic::components::Animation>();
            auto entity = rtype::logic::findEntityByNetworkID(registry, event.getNetworkId());
            auto &controllables = registry.getComponents<rtype::components::Controllable>();

            if (registry.entityHasComponent<rtype::components::Controllable>(controllables, entity)) {
                engine::logger::Logger::info("Removing controllable component from entity of Network ID: (Entity " + std::to_string(entity) + ")");
                registry.removeComponent<rtype::components::Controllable>(entity);

                animations[entity]->setOffsetX(32);
            }
        }

        if (event.getRef() == 27) {
            engine->getEngine()->publish<rtype::events::GameSoundEvent>({rtype::enums::EventOrigin::LOCAL, rtype::enums::SoundType::BOSS});
        }
    }

    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityCollisionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityCollision(engine, event);
    }

    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityKillEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        auto &registry = engine->getEngine()->getRegistry();
        auto &positions = registry.getComponents<engine::components::Position>();
        auto &netIds = registry.getComponents<game::components::NetworkID>();
        auto &hitboxes = registry.getComponents<rtype::components::Hitbox>();

        int16_t posX = 0;
        int16_t posY = 0;
        bool found = false;
        bool isBullet = false;
        bool isPowerUp = false;

        for (auto &&[i, pos, netId] : engine::ecs::Zipper(positions, netIds)) {
            if (netId.getID() == event.getNetworkId()) {
                posX = pos.getX();
                posY = pos.getY();
                found = true;

                if (i < hitboxes.size() && hitboxes[i]) {
                    auto type = hitboxes[i]->getType();

                    if (type == rtype::components::HitboxType::ALLY_BULLET || type == rtype::components::HitboxType::ENEMY_BULLET) {
                        isBullet = true;
                    }

                    if (type == rtype::components::HitboxType::PICKUP) {
                        isPowerUp = true;
                    }
                }
                break;
            }
        }

        rtype::logic::onEntityKill(engine, event);

        if (found && !isPowerUp) {
            engine::ecs::Entity entity(0);

            if (isBullet) {
                entity = engine->spawnEntity("EXPLOSION");
            } else {
                entity = engine->spawnEntity("BIG_EXPLOSION");
            }
            registry.addComponent(entity, engine::components::State(0));

            auto &newPositions = registry.getComponents<engine::components::Position>();

            if (entity < newPositions.size() && newPositions[entity]) {
                newPositions[entity]->setX(posX);
                newPositions[entity]->setY(posY);
                engine::logger::Logger::info("Spawned explosion entity at (" + std::to_string(posX) + ", " + std::to_string(posY) + ")");
            }
        }
    }

    auto onEntityUpdatePosition(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdatePositionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = rtype::logic::findEntityByNetworkID(registry, event.getNetworkId());
            auto &positions = registry.getComponents<engine::components::Position>();
            auto &controllables = registry.getComponents<rtype::components::Controllable>();

            if (entity < positions.size() && positions[entity]) {
                if (registry.entityHasComponent<rtype::components::Controllable>(controllables, entity)) {
                    return;
                }

                int16_t newX = static_cast<int16_t>(event.getPosition().getX());
                int16_t newY = static_cast<int16_t>(event.getPosition().getY());

                positions[entity]->setX(newX);
                positions[entity]->setY(newY);
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Client Logic: Failed to update position: " + std::string(e.what()));
        }
    }

    auto onEntityUpdateVelocity(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateVelocityEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityUpdateVelocity(engine, event);
    }

    auto onEntityUpdateRectangle(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateRectangleEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityUpdateRectangle(engine, event);
    }

    auto onEntityUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateScrollEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityUpdateScroll(engine, event);
    }

    auto onEntityUpdateState(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateStateEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        rtype::logic::onEntityUpdateState(engine, event);

        if (event.getState() == rtype::enums::STATE_TYPE::ATTACKING) {
            engine->getEngine()->publish<rtype::events::GameSoundEvent>({rtype::enums::EventOrigin::LOCAL, rtype::enums::SoundType::SHOOT});
        }
    }

    auto onGameSound(const std::shared_ptr<graphic::library::IAudio> &audio, const rtype::events::GameSoundEvent &event) -> void
    {
        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            audio->playSound(event.getSoundKey());
        }
    }

    auto onUIAction(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const std::shared_ptr<rtype::managers::SceneManager> &sceneManager,
                    const rtype::events::UIActionEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        auto &registry = engine->getEngine()->getRegistry();
        const std::string &action = event.getAction();

        if (action == "EXIT_GAME") {
            engine::logger::Logger::info("Action: Exit");

            engine->getEngine()->publish<rtype::events::UIButtonExitEvent>({});

            return;
        }

        if (action == "GOTO_HOME") {
            if (g_currentScene == 16) {
                std::ifstream f("config/client-config.json");
                nlohmann::json config = nlohmann::json::parse(f);

                auto &inputs = registry.getComponents<graphic::components::TextInput>();
                auto &ids = registry.getComponents<graphic::components::MenuID>();

                bool changed = false;

                for (auto &&[_, input, id] : engine::ecs::Zipper(inputs, ids)) {
                    if (ACTIONS.find(static_cast<int>(id.getID())) != ACTIONS.end()) {
                        config["keybinds"][ACTIONS[static_cast<int>(id.getID())]] = input.getValue();
                        changed = true;
                    }
                }

                if (changed) {
                    saveConfig(config);
                }
            }

            if (g_currentScene != 16 && g_currentScene != 10) {
                engine->getEngine()->publish<rtype::events::NetworkDisconnectEvent>({rtype::enums::EventOrigin::LOCAL, handler->getClientEndpoint()});
            }

            sceneManager->changeScene(10, true);
            g_currentScene = 10;

            return;
        }

        if (action == "GOTO_LEADERBOARD") {
            engine::logger::Logger::info("Action: Open Leaderboard");

            g_targetScene = 17;

            auto &inputs = registry.getComponents<graphic::components::TextInput>();
            std::string username = "Anonymous";

            for (auto &&[_, input] : engine::ecs::Zipper(inputs)) {
                if (!input.getValue().empty()) {
                    username = input.getValue();
                    break;
                }
            }

            engine->getEngine()->publish<rtype::events::NetworkConnectEvent>({rtype::enums::EventOrigin::LOCAL, username});

            return;
        }

        if (action == "GOTO_LOBBY_BROWSER" || action == "GOTO_LOBBY_BROWSER_ONLY" || action == "REFRESH_LOBBY_LIST") {
            engine::logger::Logger::info("Action: Open Lobby Browser");

            if (action == "GOTO_LOBBY_BROWSER") {
                g_targetScene = 11;

                auto &inputs = registry.getComponents<graphic::components::TextInput>();
                std::string username = "Anonymous";

                for (auto &&[_, input] : engine::ecs::Zipper(inputs)) {
                    if (!input.getValue().empty()) {
                        username = input.getValue();

                        break;
                    }
                }

                engine->getEngine()->publish<rtype::events::NetworkConnectEvent>({rtype::enums::EventOrigin::LOCAL, username});
                return;
            }

            if (action == "GOTO_LOBBY_BROWSER_ONLY") {
                sceneManager->changeScene(11, true);
                g_currentScene = 11;
            }

            if (action == "REFRESH_LOBBY_LIST") {
                auto &types = registry.getComponents<rtype::components::Type>();
                std::vector<engine::ecs::Entity> toKill;

                for (size_t i = 0; i < types.size(); i++) {
                    if (types[i] && types[i]->getType() == 105) {
                        toKill.emplace_back(i);
                    }
                }

                for (const auto &e : toKill) {
                    registry.killEntity(e);
                }
            }

            engine->getEngine()->publish<rtype::events::LobbyFetchEvent>({rtype::enums::EventOrigin::LOCAL, game::network::Endpoint{}});

            return;
        }

        if (action == "CREATE_LOBBY_REQUEST") {
            engine::logger::Logger::info("Action: Requesting Lobby Creation");

            sceneManager->changeScene(12, true);
            g_currentScene = 12;

            return;
        }

        //- LOBBY
        if (action == "CONFIRM_CREATE_LOBBY") {
            auto &inputs = registry.getComponents<graphic::components::TextInput>();
            auto &ids = registry.getComponents<graphic::components::MenuID>();

            std::string lobbyName = "Hello World";

            for (auto &&[_, input, id] : engine::ecs::Zipper(inputs, ids)) {
                if (id.getID() == 2 && !input.getValue().empty()) {
                    lobbyName = input.getValue();
                }
            }

            sceneManager->changeScene(13, true);
            g_currentScene = 13;

            auto &textComps = registry.getComponents<engine::components::Text>();
            auto &idComps = registry.getComponents<graphic::components::MenuID>();
            for (auto &&[_, txt, menuId] : engine::ecs::Zipper(textComps, idComps)) {
                if (menuId.getID() == 3) {
                    txt.setText(lobbyName);
                }
            }

            engine->getEngine()->publish<rtype::events::LobbyCreateEvent>({rtype::enums::EventOrigin::LOCAL, 4, lobbyName});

            return;
        }

        if (action.starts_with("JOIN_LOBBY ")) {
            uint32_t id = std::stoul(action.substr(11));
            g_pendingLobbyName = "Hello World";

            engine::logger::Logger::info("Action: Joining Lobby " + action.substr(11));

            auto &netIds = registry.getComponents<game::components::NetworkID>();
            auto &types = registry.getComponents<rtype::components::Type>();
            auto &texts = registry.getComponents<engine::components::Text>();

            for (auto &&[_, netId, type, txt] : engine::ecs::Zipper(netIds, types, texts)) {
                if (type.getType() == 105 && netId.getID() == id) {
                    size_t pos = txt.getText().find("] ");

                    if (pos != std::string::npos) {
                        g_pendingLobbyName = txt.getText().substr(pos + 2);
                    }

                    break;
                }
            }

            engine->getEngine()->publish<rtype::events::LobbyJoinEvent>({rtype::enums::EventOrigin::LOCAL, id, game::network::Endpoint{}});

            return;
        }

        if (action == "LEAVE_LOBBY") {
            engine::logger::Logger::info("Action: Quitter le salon");

            engine->getEngine()->publish<rtype::events::LobbyLeaveEvent>({rtype::enums::EventOrigin::LOCAL, game::network::Endpoint{}});

            auto &types = registry.getComponents<rtype::components::Type>();
            std::vector<engine::ecs::Entity> toKill;

            for (size_t i = 0; i < types.size(); i++) {
                if (types[i] && types[i]->getType() == 110) {
                    toKill.emplace_back(i);
                }
            }

            for (auto e : toKill) {
                registry.killEntity(e);
            }

            sceneManager->changeScene(11, true);
            g_currentScene = 11;

            engine->getEngine()->publish<rtype::events::LobbyFetchEvent>({rtype::enums::EventOrigin::LOCAL, game::network::Endpoint{}});

            return;
        }

        if (action == "TOGGLE_READY") {
            engine::logger::Logger::info(std::string("Action: Ready -> ") + (!g_isReady ? "YES" : "NO"));

            g_isReady = !g_isReady;

            engine->getEngine()->publish<rtype::events::LobbyReadyEvent>({rtype::enums::EventOrigin::LOCAL, g_myNetworkId, g_isReady});

            return;
        }

        if (action == "SEND_MESSAGE") {
            auto &inputs = registry.getComponents<graphic::components::TextInput>();
            auto &ids = registry.getComponents<graphic::components::MenuID>();
            auto &texts = registry.getComponents<engine::components::Text>();

            for (auto &&[i, input, id] : engine::ecs::Zipper(inputs, ids)) {
                if (id.getID() == 210) {
                    std::string msg = input.getValue();

                    if (!msg.empty()) {
                        engine->getEngine()->publish<rtype::events::LobbyMessageEvent>({rtype::enums::EventOrigin::LOCAL, g_myNetworkId, msg});

                        input.setValue("");

                        if (i < texts.size() && texts[i]) {
                            texts[i]->setText("");
                        }
                    }

                    break;
                }
            }

            return;
        }

        if (action == "GOTO_SETTINGS") {
            engine::logger::Logger::info("Action: Open settings");

            sceneManager->changeScene(16, true);
            g_currentScene = 16;

            std::ifstream f("config/client-config.json");
            nlohmann::json config = nlohmann::json::parse(f);

            updateSettingsText(*engine, config);
            return;
        }

        if (action == "TOGGLE_KEYBOARD") {
            std::ifstream f("config/client-config.json");
            nlohmann::json config = nlohmann::json::parse(f);

            config["keyboard"] = (config.value("keyboard", "QWERTY") == "AZERTY") ? "QWERTY" : "AZERTY";

            saveConfig(config);

            sceneManager->changeScene(16, true);
            g_currentScene = 16;

            updateSettingsText(*engine, config);

            return;
        }
    }

    auto onDevDirectConnect(const std::shared_ptr<Handler> &handler, const rtype::events::DevDirectConnectEvent &event) -> void
    {
        rtype::logic::displayEvent(event);

        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            client::protocol::handleSendDevDirectConnect(handler, event);
        }
    }
}
