// main.cpp

/*includes*/
//c++
#include <iostream>

//imgui-SFML integration
#include "imgui.h"
#include "imgui-SFML.h"

// SFML for rendering and window management
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>

// Box2D physics engine
#include "SFML/Graphics/Sprite.hpp"
#include <numbers>

//box2d
#include "box2d/box2d.h"

//custom
#include "collisionHandler.h"
#include "entities/movableEntities/Player.h"
#include "Constants.h"
#include "startmenu.h"
#include "Settings/SettingsMenu.h"
#include "InputHandler.h"
#include "entities/movableEntities/Enemies/meleeEnemy.h"
#include "Room.h"
#include "entities/movableEntities/Projectile/Projectile.h"
#include "Inventory/PlayerInventory.h"
#include "Items/Item.h"
#include "Inventory/Inventory.h"
#include "Inventory/InventoryManager.h"
#include "Inventory/Slot.h"
#include "entities/staticEntities/Experience/Experience.h"
#include "entities/staticEntities/Experience/FadingText.h"
#include "entityHandler.h"

using namespace Entity;

/// Application states for main loop
enum class AppState {
    Menu, Settings, Credits, Game, Exit , GameLoop
};



/**
 * @brief Entry point of the AgileCrawler application.
 * @return Exit status code (0 for success).
 */
int main() {
    std::vector<std::unique_ptr<Projectile>> projectiles;

    bool arrowSpawned = false;
    int ArrowCooldown = 0;
    // Create SFML window and initialize ImGui-SFML
    sf::RenderWindow m_Window(
            sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
            "AgileCrawler"
    );
    m_Window.setFramerateLimit(FPS);
    ImGui::SFML::Init(m_Window);


    AppState m_State = AppState::Menu;

    // Main state machine loop
    while (m_State != AppState::Exit) {
        switch (m_State) {
            case AppState::Menu: {
                // Display Start Menu and capture choice
                StartMenu m_StartMenu(m_Window);
                const int m_Choice = m_StartMenu.run();

                // Map choices to states
                // 0=NewGame,1=LoadGame -> Game
                // 2=Settings -> Settings, 3=Credits -> Credits, else Exit
                if (m_Choice == 0 )
                    m_State = AppState::Game;
                else if (m_Choice ==1)
                    m_State = AppState::Game; // Load game logic can be added later)
                else if (m_Choice == 2)
                    m_State = AppState::Settings;
                else if (m_Choice == 3)
                    m_State = AppState::Credits;
                else
                    m_State = AppState::Exit;
                break;
            }

            case AppState::Settings: {
                SettingsMenu m_SettingsMenu(m_Window);
                const int m_Choice = m_SettingsMenu.run();

                m_State = m_Choice == -1 ? AppState::Exit : AppState::Menu;
                break;
            }

            case AppState::Credits: {
                // Empty credits screen with back button
                bool b_Back = false;
                sf::Clock m_CreditsClock;

                while (m_Window.isOpen() && !b_Back) {
                    sf::Event m_Event{};
                    while (m_Window.pollEvent(m_Event)) {
                        ImGui::SFML::ProcessEvent(m_Event);
                        if (m_Event.type == sf::Event::Closed) {
                            m_State = AppState::Exit;
                            m_Window.close();
                            b_Back = true;
                        }
                        if (m_Event.type == sf::Event::Resized) {
                            sf::FloatRect visibleArea(0, 0, m_Event.size.width, m_Event.size.height);
                            m_Window.setView(sf::View(visibleArea));
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_CreditsClock.restart());

                    constexpr float c_padding = 300.0f;
                    const sf::Vector2u c_winSize = m_Window.getSize();

                    ImGui::SetNextWindowPos(ImVec2(2*c_padding, c_padding), ImGuiCond_Always);
                    ImGui::SetNextWindowSize(
                        ImVec2(c_winSize.x - 4*c_padding, c_winSize.y - 2 * c_padding),
                        ImGuiCond_Always
                    );


                    // Render Credits UI
                    ImGui::Begin("Credits",
                                 nullptr,
                                 ImGuiWindowFlags_NoTitleBar |
                                 ImGuiWindowFlags_NoResize |
                                 ImGuiWindowFlags_AlwaysAutoResize |
                                 ImGuiWindowFlags_NoMove
                                 );
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 1.0f, 1.0f),"Agile Crawler");

                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Spacing();

                    ImGui::Text("Product Owner - Mark Triloff");
                    ImGui::Text("Scrum Master - Jason Buche");
                    ImGui::Text("Dev - Max Bergmann");
                    ImGui::Text("Dev - Christian Hohner");
                    ImGui::Text("Dev - Patrik Kallaba");
                    ImGui::Text("Dev - Malte Kiehn");
                    ImGui::Text("Dev - Lukas Lensinger");
                    ImGui::Text("Dev - Justus Sager");
                    ImGui::Text("Dev - Lukas Schlicher");
                    ImGui::Text("Dev - Michael Jerome Titze");

                    ImGui::Spacing();
                    ImGui::Separator();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Spacing();
                    ImGui::Text("                      ");
                    ImGui::SameLine();
                    if (ImGui::Button("<< Back"))
                        b_Back = true;
                    ImGui::SameLine();
                    ImGui::Text("                      ");
                    ImGui::End();
                    m_Window.clear();
                    ImGui::SFML::Render(m_Window);
                    m_Window.display();
                }
                // Return to menu if not exiting
                if (m_State != AppState::Exit)
                    m_State = AppState::Menu;
                break;
            }

            case AppState::GameLoop: {

            }

            case AppState::Game: {
                // Initialize Box2D world
                b2WorldDef worldDef = b2DefaultWorldDef();
                worldDef.gravity = b2Vec2{0, 0};
                worldDef.enableSleep = false;
                b2WorldId m_WorldId{b2CreateWorld(&worldDef)};

                entityHandler::getInstance(m_WorldId);
                collisionHandler collisionHandler;
                //creating the default room
                Room room(m_WorldId);
                //calculate offset to center the room later
                int offsetX{(WINDOW_WIDTH - room.room_width * room.tile_size) / 2};
                int offsetY{(WINDOW_HEIGHT - room.room_height * room.tile_size) / 2};
                //load the rooms collision with position based on the offset
                room.load(offsetX, offsetY);

                //creating custom room
                int layout[ROOM_HEIGHT][ROOM_WIDTH] = {
                        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                        {1, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 1},
                        {1, 3, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 3, 1},
                        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                        {1, 0, 4, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 3, 0, 0, 4, 0, 1},
                        {1, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 1},
                        {1, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1},
                        {1, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                        {1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1},
                        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                        {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2},
                        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                        {1, 3, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 3, 1},
                        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 1},
                        {1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 4, 0, 1},
                        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 1},
                        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1},
                        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
                        {1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1},
                        {1, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 1},
                        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                };
                Room customRoom{m_WorldId, layout};

                //
                Room currentRoom{customRoom};

                // Calculate physics scaling
                const float m_WidthBox2D = WINDOW_WIDTH / PPM;
                const float m_HeightBox2D = WINDOW_HEIGHT / PPM;

                // Setup screen boundaries
                auto createBoundaries = [&]() {
                    b2BodyDef boundaryDef = b2DefaultBodyDef();
                    boundaryDef.position = b2Vec2{0.0f, 0.0f};
                    b2BodyId boundaryId = b2CreateBody(m_WorldId, &boundaryDef);

                    b2ShapeDef shapeDef = b2DefaultShapeDef();
                    shapeDef.material.friction = 0.3f;

                    std::array<b2Segment, 4> edges = {
                            b2Segment{
                                    {0,            m_HeightBox2D},
                                    {m_WidthBox2D, m_HeightBox2D}
                            },
                            b2Segment{
                                    {0,            0},
                                    {m_WidthBox2D, 0}
                            },
                            b2Segment{
                                    {0, 0},
                                    {0, m_HeightBox2D}
                            },
                            b2Segment{
                                    {m_WidthBox2D, 0},
                                    {m_WidthBox2D, m_HeightBox2D}
                            }
                    };
                    for (auto &e: edges) {
                        b2CreateSegmentShape(boundaryId, &shapeDef, &e);
                    }
                };
                createBoundaries();

                float timeStep = 1.0f / FPS;
                int subStepCount = 4;

                sf::Clock m_GameClock;

                // Key binds
                InputHandler::Instance()->bindKey(Settings::get().moveForwardKey);
                InputHandler::Instance()->bindKey(Settings::get().moveRightKey);
                InputHandler::Instance()->bindKey(Settings::get().moveLeftKey);
                InputHandler::Instance()->bindKey(Settings::get().moveBackwardKey);
                InputHandler::Instance()->bindKey(Settings::get().jumpKey);

                // create a chestsa
                entityHandler::getInstance().createItemContainer(
                        CONTAINER_TYPE::CHEST, 10, 5,
                        {10, 10},
                        {Item(15), Item(18), Item(26)},
                        {1, 2, 3}
                );

                //creating a MovingItem a la manzke
                b2Vec2 playerPosition { rand() % WINDOW_WIDTH / PPM, rand() % WINDOW_HEIGHT / PPM };
               entityHandler::getInstance().createPlayer(playerPosition);

                b2Vec2 enemyPosition { rand() % WINDOW_WIDTH / PPM, rand() % WINDOW_HEIGHT / PPM };
                //creating a melee enemy
                entityHandler::getInstance().createEnemy(enemyPosition, {Item(15)}, {1});

                b2Vec2 npcPosition { rand() % WINDOW_WIDTH / PPM, rand() % WINDOW_HEIGHT / PPM };
                entityHandler::getInstance().createExpNPC(npcPosition, "Achilles");

                //creating an Inventory
                Inventory hotbar(5, 5, INVENTORY_TYPES::HOTBAR);

                PlayerInventory playerInventory(10, 5, INVENTORY_TYPES::PLAYER_INVENTORY);
                bool inventoryVisible = false;

                //Test Item for the inventory
                playerInventory.getSlot(0).setItem(Item(15));
                playerInventory.getSlot(0).setAmount(1);
                playerInventory.getSlot(1).setItem(Item(18));
                playerInventory.getSlot(1).setAmount(2);
                playerInventory.getSlot(2).setItem(Item(26));
                playerInventory.getSlot(2).setAmount(3);

                sf::Vector2i mousePosition;

                while (m_Window.isOpen()) {
                    float deltaTime = m_GameClock.restart().asSeconds();
                    sf::Event event;


                    while (m_Window.pollEvent(event)) {
                        ImGui::SFML::ProcessEvent(event);
                        InputHandler::Instance()->updateReleases(event);

                        // close event
                        if (event.type == sf::Event::Closed) {
                            m_State = AppState::Exit;
                            m_Window.close();
                        }
                        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::I) {
                            inventoryVisible = !inventoryVisible;
                        }
                    }
                    ImGui::SFML::Update(m_Window, m_GameClock.restart());

                    if (InputHandler::Instance()->keyDown(Settings::get().jumpKey)) {
                        if (!arrowSpawned) {
                            entityHandler::getInstance().createProjectile();
                            arrowSpawned = true;
                        }
                    }

                    auto player {entityHandler::getInstance().getPlayer()};
                    // Up-Down Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveForwardKey)) {
                        player->setLinearVelocity({player->getLinearVelocity().x, -PLAYER_SPEED});
                    } else if (InputHandler::Instance()->keyDown(Settings::get().moveBackwardKey)) {
                        player->setLinearVelocity({player->getLinearVelocity().x, PLAYER_SPEED});
                    } else {
                        player->setLinearVelocity({player->getLinearVelocity().x, 0});
                    }
                    // Left-Right Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveRightKey)) {
                        player->setLinearVelocity({PLAYER_SPEED, player->getLinearVelocity().y});
                    } else if (InputHandler::Instance()->keyDown(Settings::get().moveLeftKey)) {
                        player->setLinearVelocity({-PLAYER_SPEED, player->getLinearVelocity().y});
                    } else {
                        player->setLinearVelocity({0, player->getLinearVelocity().y});
                    }
                    // Rotation
                    mousePosition = InputHandler::Instance()->getMousePosition(m_Window);

                    ImGui::Begin("Hello, world!");
                    ImGui::Begin("Hello, world!", nullptr, ImGuiWindowFlags_None);
                    if (ImGui::Button("attack enemy")) {
                        auto &enemies = entityHandler::getInstance().getEnemies();
                        if (!enemies.empty()) {
                            auto &enemy = enemies.front();
                            if (enemy->isSpawned()) {
                                enemy->setCurrentHp(enemy->getCurrentHp() - 20);
                                enemy->onHit(20);
                            }
                        }
                    }

                    if (ImGui::Button("Load Room")) {
                        if (!currentRoom.getIsRoomLoaded()) {
                            currentRoom.load(offsetX, offsetY);
                            currentRoom.setIsRoomLoaded(true);
                        }
                    }

                    if (ImGui::Button("Unload Room")) {
                        if (currentRoom.getIsRoomLoaded()) {
                            currentRoom.unload();
                            currentRoom.setIsRoomLoaded(false);
                        }
                    }

                    // Display enemy health

                    ImGui::End();
                    ImGui::End();

                    for (auto& npc: entityHandler::getInstance().getNPCs())
                    {
                        npc->openShop();
                    }

                    // Update loop
                    entityHandler::getInstance().updateEntities(deltaTime);

                    // update player rotation
                    b2Vec2 relativePos{
                            static_cast<float>(mousePosition.x) - player->getPosition().x * PPM,
                            static_cast<float>(mousePosition.y) - player->getPosition().y * PPM
                    };
                    float rotation = atan2(relativePos.y, relativePos.x);
                    player->setRotation(b2MakeRot(rotation - PI / 2));

                    InputHandler::Instance()->update();

                    // =======================Test Code=======================


                    // Lade die Schriftart
                    sf::Font font;
                    if (!font.loadFromFile("../../assets/fonts/arial.ttf"))
                    {
                        std::cerr << "Fehler beim Laden der Schriftart!" << std::endl;
                        return -1;
                    }

                    // Erstelle das Text-Objekt für die XP-Anzeige
                    sf::Text xpText;
                    xpText.setFont(font);
                    xpText.setCharacterSize(24); // Textgröße
                    xpText.setFillColor(sf::Color::White); // Textfarbe
                    xpText.setPosition(10.f, 10.f); // Position in der oberen linken Ecke

                    // Beispiel-XP des Spielers (normalerweise kommt dies aus der Player-Klasse)
                    int playerXP = entityHandler::getInstance().getPlayer()->getExp();

                    // Im Spiel-Loop, direkt nach m_Window.clear():
                    xpText.setString("XP: " + std::to_string(playerXP));


                    //========================================================

                    // render loop
                    m_Window.setView(m_Window.getDefaultView());
                    m_Window.clear();

                    m_Window.draw(xpText);
                    if (currentRoom.getIsRoomLoaded()) {
                        //Render the room with the offset to center it on screen
                        currentRoom.render(m_Window, offsetX, offsetY);
                    }

                    entityHandler::getInstance().render(m_Window);

                    if (ArrowCooldown > FPS * 0.01) {
                        arrowSpawned = false;
                        ArrowCooldown = 0;
                    } else {
                        ArrowCooldown++;
                    }

                    if (inventoryVisible) //Draw all open inventories
                    {
                        InventoryManager::drawAllOpenInventories(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                    } else //Hotbar is always visible
                    {
                        hotbar.drawSlots(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                        hotbar.drawItems(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                    }

                    //handle collisions
                    collisionHandler.handleCollision(m_WorldId);

                    //remove dead entities
                    entityHandler::getInstance().removeEnemies();
                    entityHandler::getInstance().removeProjectiles();

                    //render imgui
                    ImGui::SFML::Render(m_Window);
                    //display everything
                    m_Window.display();
                    //simulate physics
                    b2World_Step(m_WorldId, timeStep, subStepCount);

                }

                //ending the program, destructing all objects
                //destroying the created world
                if (currentRoom.getIsRoomLoaded()) {
                    currentRoom.unload();
                }

                entityHandler::getInstance().~entityHandler();
                b2DestroyWorld(m_WorldId);
                // Return to menu if still open
                if (m_Window.isOpen())
                    m_State = AppState::Menu;
                break;
            }
            default:
                break;
        }
    }

    // Shutdown ImGui-SFML
    ImGui::SFML::Shutdown();
}
