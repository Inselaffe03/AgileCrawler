// main.cpp

/*includes*/
//c++
#include <iostream>

// libs
#include "imgui.h"
#include "imgui-SFML.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include "SFML/Graphics/Sprite.hpp"
#include "box2d/box2d.h"

// custom
#include "collisionHandler.h"
#include "Constants.h"
#include "startmenu.h"
#include "Settings/SettingsMenu.h"
#include "InputHandler.h"
#include "Level.h"
#include "entities/movableEntities/Enemies/meleeEnemy.h"
#include "Room.h"
#include "entities/movableEntities/Projectile/Projectile.h"
#include "Inventory/PlayerInventory.h"
#include "Items/Item.h"
#include "Inventory/Inventory.h"
#include "Inventory/InventoryManager.h"
#include "Menus/DeathMenu.h"
#include "Menus/PauseMenu.h"
#include "entityHandler.h"
#include "Inventory/Hotbar.h"
#include "Items/ItemFactory.h"
#include "Menus/PlayerClassMenu.h"
#include "Settings/AudioManager.h"
#include "Inventory/Hotbar.h"
#include "Items/ItemFactory.h"
#include "levelGenerator.h"

using namespace Entity;

/// Application states for main loop
enum class AppState
{
    Menu, Settings, Credits, Game, Exit, ClassSelection
};

/**
 * @brief Entry point of the AgileCrawler application.
 * @return Exit status code (0 for success).
 */
int main()
{
    auto& settings = Settings::get();
    std::cout << "[main] Settings geladen: volAll=" << settings.volAll << std::endl;

    std::vector<std::unique_ptr<Projectile> > projectiles;

    bool arrowSpawned = false;
    int ArrowCooldown = 0;
    // Create SFML window and initialize ImGui-SFML
    sf::RenderWindow m_Window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "AgileCrawler"
    );
    m_Window.setFramerateLimit(FPS);
    ImGui::SFML::Init(m_Window);


    AppState m_State { AppState::Menu };
    PlayerClass selectedClass;

    // Main state machine loop
    while (m_State != AppState::Exit)
    {
        switch (m_State)
        {
            case AppState::Menu:
            {
                // Display Start Menu and capture choice
                AudioManager::getInstance().playMusic("../../assets/sounds/music/startmenu_music.ogg", true);
                StartMenu m_StartMenu(m_Window);
                const int m_Choice = m_StartMenu.run();

                // Map choices to states
                // 0=NewGame,1=LoadGame -> Game
                // 2=Settings -> Settings, 3=Credits -> Credits, else Exit
                if (m_Choice == 0)
                    m_State = AppState::ClassSelection;
                else if (m_Choice == 1)
                    m_State = AppState::ClassSelection; // Load game logic can be added later
                else if (m_Choice == 2)
                    m_State = AppState::Settings;
                else if (m_Choice == 3)
                    m_State = AppState::Credits;
                else
                    m_State = AppState::Exit;
                break;
            }

            case AppState::Settings:
            {
                AudioManager::getInstance().stopMusic();
                AudioManager::getInstance().playMusic("../../assets/sounds/music/settings_menu_music.ogg", true);
                SettingsMenu m_SettingsMenu(m_Window);
                const int m_Choice = m_SettingsMenu.run();

                m_State = m_Choice == -1 ? AppState::Exit : AppState::Menu;
                break;
            }

            case AppState::Credits:
            {
                // Empty credits screen with back button
                bool b_Back = false;
                sf::Clock m_CreditsClock;

                // Initialisiere den AudioManager
                AudioManager::getInstance().init();

                // Starte Hintergrundmusik
                AudioManager::getInstance().playMusic("../../assets/sounds/music/background_music.ogg", true);

                while (m_Window.isOpen() && !b_Back)
                {
                    sf::Event m_Event {};
                    while (m_Window.pollEvent(m_Event))
                    {
                        ImGui::SFML::ProcessEvent(m_Event);
                        if (m_Event.type == sf::Event::Closed)
                        {
                            m_State = AppState::Exit;
                            m_Window.close();
                            b_Back = true;
                        }
                        if (m_Event.type == sf::Event::Resized)
                        {
                            sf::FloatRect visibleArea(0, 0, m_Event.size.width, m_Event.size.height);
                            m_Window.setView(sf::View(visibleArea));
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_CreditsClock.restart());

                    constexpr float c_padding = 300.0f;
                    const sf::Vector2u c_winSize = m_Window.getSize();

                    ImGui::SetNextWindowPos(ImVec2(2 * c_padding, c_padding), ImGuiCond_Always);
                    ImGui::SetNextWindowSize(
                        ImVec2(c_winSize.x - 4 * c_padding, c_winSize.y - 2 * c_padding),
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
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 1.0f, 1.0f), "Agile Crawler");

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

            case AppState::ClassSelection:
            {
                PlayerClassMenu m_PlayerClassMenu(m_Window);
                const int m_Choice = m_PlayerClassMenu.run();

                if (m_Choice == 1)
                {
                    selectedClass = BARBAR;
                    m_State = AppState::Game;
                }
                else if (m_Choice == 2)
                {
                    selectedClass = RANGER;
                    m_State = AppState::Game;
                }
                else if (m_Choice == 3)
                {
                    selectedClass = MAGE;
                    m_State = AppState::Game;
                }
                else if (m_Choice == 4)
                    m_State = AppState::Menu;
                else if (m_Choice == -1)
                    m_State = AppState::Exit;
                break;
            }

            case AppState::Game:
            {
                //==========================Initialization START==========================//

                // Setze gespeicherte Lautstärke-Werte aus Settings
                AudioManager::getInstance().setMasterVolume(Settings::get().volAll);
                AudioManager::getInstance().setMusicVolume(Settings::get().volMusic);
                AudioManager::getInstance().setEffectsVolume(Settings::get().volEffects);

                // Initialisiere den AudioManager
                AudioManager::getInstance().init();

                std::cout << "[main] AudioManager init done" << std::endl;

                // Starte Hintergrundmusik
                AudioManager::getInstance().playMusic("../../assets/sounds/music/background_music.ogg", true);

                // Initialize Box2D world
                b2WorldDef worldDef = b2DefaultWorldDef();
                worldDef.gravity = b2Vec2 { 0, 0 };
                worldDef.enableSleep = false;
                b2WorldId m_WorldId { b2CreateWorld(&worldDef) };

                entityHandler::getInstance(m_WorldId);
                collisionHandler collisionHandler;

                //Initialising the Level
                levelGenerator Level {m_WorldId,4};

                // Boolean value for handling multiple things after a room change
                bool roomWasChanged {false};
                // Cooldown for avoiding continuous room changes
                int change_cooldown {0};

                // Calculate physics scaling
                const float m_WidthBox2D = WINDOW_WIDTH / PPM;
                const float m_HeightBox2D = WINDOW_HEIGHT / PPM;

                // Setup screen boundaries
                auto createBoundaries = [&]()
                {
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
                    for (auto &e: edges)
                    {
                        b2CreateSegmentShape(boundaryId, &shapeDef, &e);
                    }
                };
                createBoundaries();

                float timeStep = 1.0f / FPS;
                int subStepCount = 4;

                sf::Clock m_GameClock;

                // Key binds
                Settings::get().bindKeys();
                InputHandler::Instance()->bindKey(sf::Keyboard::Escape);

                //creating an Inventory
                Hotbar hotbar(5, 5, INVENTORY_TYPES::HOTBAR, m_WorldId);
                bool inventoryVisible {false};
                bool playerTraitsVisible{false};

                //creating a MovingItem a la manzke
                b2Vec2 playerPosition { Level.currentRoom->player_spawn };
                entityHandler::getInstance().createPlayer(playerPosition, selectedClass, hotbar);

                //Player holding weapon in hotbar slot 0
                hotbar.setActiveSlotIndex(0, m_WorldId, entityHandler::getInstance().getPlayer());

                std::vector<std::shared_ptr<Item>> enemyItems = {ItemFactory::createItem(Items::GreenStaff)};

                bool m_GamePaused{false};

                sf::Vector2i mousePosition;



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


                //==========================Game Initialization END==========================

                //==========================Game Input Handling START==========================
                while (m_Window.isOpen())
                {
                    auto player { entityHandler::getInstance().getPlayer() };

                    // Pause Menu Handling
                    if (m_GamePaused)
                    {
                        PauseMenu m_PauseMenu(m_Window);
                        const int m_Choice = m_PauseMenu.run();
                        if (m_Choice == 1)
                        {
                            m_GamePaused = false;
                        }
                        else if (m_Choice == 2)
                        {
                            SettingsMenu m_SettingsMenu(m_Window);
                            m_SettingsMenu.run();
                            continue;
                        }
                        else if (m_Choice == 3)
                        {
                            m_State = AppState::Menu;
                            break;
                        }
                        else if (m_Choice == -1)
                        {
                            m_State = AppState::Exit;
                            break;
                        }
                    }

                    float deltaTime { m_GameClock.restart().asSeconds() };
                    sf::Event event;

                    while (m_Window.pollEvent(event))
                    {
                        if (event.type == sf::Event::KeyPressed || event.type == sf::Event::KeyReleased)
                        {
                            if (event.key.code >= 0 && event.key.code < sf::Keyboard::KeyCount)
                            {
                                ImGui::SFML::ProcessEvent(event);
                            }
                        }
                        else
                        {
                            ImGui::SFML::ProcessEvent(event);
                        }

                        InputHandler::Instance()->updateReleases(event);

                        // close event
                        if (event.type == sf::Event::Closed)
                        {
                            m_State = AppState::Exit;
                            m_Window.close();
                        }
                    }


                    if (InputHandler::Instance()->keyPress(sf::Keyboard::Escape))
                        m_GamePaused = !m_GamePaused;

                    if (InputHandler::Instance()->keyPress(Settings::get().inventoryKey))
                    {
                        inventoryVisible = !inventoryVisible;
                    }

                    if (InputHandler::Instance()->keyPress(Settings::get().playerTraitsKey))
                    {
                        playerTraitsVisible = !playerTraitsVisible;
                    }

                    if (InputHandler::Instance()->keyPress(Settings::get().attackKey))
                    {
                        hotbar.handleActionPress();
                    }
                    if (InputHandler::Instance()->keyDown(Settings::get().attackKey))
                    {
                        hotbar.handleActionHold(deltaTime);
                    }
                    if (InputHandler::Instance()->keyRelease(Settings::get().attackKey))
                    {
                        hotbar.handleActionRelease();
                    }
                    if (InputHandler::Instance()->keyPress(Settings::get().hotbarHotkey1))
                    {
                        hotbar.setActiveSlotIndex(0, m_WorldId, player);
                    }
                    else if (InputHandler::Instance()->keyPress(Settings::get().hotbarHotkey2))
                    {
                        hotbar.setActiveSlotIndex(1, m_WorldId, player);
                    }
                    else if (InputHandler::Instance()->keyPress(Settings::get().hotbarHotkey3))
                    {
                        hotbar.setActiveSlotIndex(2, m_WorldId, player);
                    }
                    else if (InputHandler::Instance()->keyPress(Settings::get().hotbarHotkey4))
                    {
                        hotbar.setActiveSlotIndex(3, m_WorldId, player);
                    }
                    else if (InputHandler::Instance()->keyPress(Settings::get().hotbarHotkey5))
                    {
                        hotbar.setActiveSlotIndex(4, m_WorldId, player);
                    }


                    // Up-Down Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveForwardKey))
                    {
                        player->setLinearVelocity({ player->getLinearVelocity().x, -entityHandler::getInstance().getPlayer()->getSpeed() });
                    }
                    else if (InputHandler::Instance()->keyDown(Settings::get().moveBackwardKey))
                    {
                        player->setLinearVelocity({ player->getLinearVelocity().x, entityHandler::getInstance().getPlayer()->getSpeed() });
                    }
                    else
                    {
                        player->setLinearVelocity({ player->getLinearVelocity().x, 0 });
                    }
                    // Left-Right Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveRightKey))
                    {
                        player->setLinearVelocity({ entityHandler::getInstance().getPlayer()->getSpeed(), player->getLinearVelocity().y });
                    }
                    else if (InputHandler::Instance()->keyDown(Settings::get().moveLeftKey))
                    {
                        player->setLinearVelocity({ -entityHandler::getInstance().getPlayer()->getSpeed(), player->getLinearVelocity().y });
                    }
                    else
                    {
                        player->setLinearVelocity({ 0, player->getLinearVelocity().y });
                    }

                    InputHandler::Instance()->update();

                    // Rotation
                    mousePosition = InputHandler::Instance()->getMousePosition(m_Window);
                    //==========================Game Input Handling END==========================


                    //==========================Game Calculations START============================

                    // Death Screen
                    if (player->getHp() <= 0)
                    {
                        DeathMenu m_DeathMenu(m_Window);
                        const int m_Choice = m_DeathMenu.run();

                        if (m_Choice == 1)
                            m_State = AppState::Menu;
                        else if (m_Choice == 2)
                            m_State = AppState::Game;
                        else if (m_Choice == -1)
                            m_State = AppState::Exit;
                        break;
                    }

                    ImGui::SFML::Update(m_Window, m_GameClock.restart());

                    ImGui::Begin("Demo-Menu");
                    ImGui::Begin("Demo-Menu", nullptr, ImGuiWindowFlags_None);

                    if (ImGui::Button("attack enemy"))
                    {
                        auto& enemies = entityHandler::getInstance().getEnemies();
                        if (!enemies.empty())
                        {
                            auto& enemy = enemies.front();
                            if (enemy->isSpawned())
                            {
                                enemy->setCurrentHp(enemy->getCurrentHp() - entityHandler::getInstance().getPlayer()->getDamage());
                                enemy->onHit(200);
                            }
                        }
                    }

                    if (ImGui::Button("attack player"))
                    {
                        player->damage(10);
                        std::cout << "Player HP: " << player->getHp() << std::endl;
                    }

                    if (ImGui::Button("Go Shop"))
                    {
                        std::cout << "Visiting the Shop" << std::endl;
                        //cleanup the current Room
                        if (!Level.currentRoom->traders_in_room.empty())
                        {
                            for (int trade {0}; trade<Level.currentRoom->traders_in_room.size(); trade++)
                            {
                                Level.currentRoom->traders_in_room[trade]->Despawn();
                            }
                        }
                        if (!Level.currentRoom->trainers_in_room.empty())
                        {
                            for (int train {0}; train<Level.currentRoom->trainers_in_room.size(); train++)
                            {
                                Level.currentRoom->trainers_in_room[train]->Despawn();
                            }
                        }
                        if (!Level.currentRoom->chests_in_room.empty())
                        {
                            for (int c {0}; c<Level.currentRoom->chests_in_room.size(); c++)
                            {
                                Level.currentRoom->chests_in_room[c]->Despawn();
                            }
                        }
                        entityHandler::getInstance().removeAllItemContainer();
                        Level.goShop();
                        player->setPosition(Level.currentRoom->south_spawn);
                        //set to true to handle spawns later on
                        roomWasChanged = true;
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Go North"))
                    {
                        if (!Level.currentLevel().isBlockadeNorth())
                        {
                            std::cout << "North transition triggered." << std::endl;
                            //cleanup the current Room
                            if (!Level.currentRoom->traders_in_room.empty())
                            {
                                for (int trade {0}; trade<Level.currentRoom->traders_in_room.size(); trade++)
                                {
                                    Level.currentRoom->traders_in_room[trade]->Despawn();
                                }
                            }
                            if (!Level.currentRoom->trainers_in_room.empty())
                            {
                                for (int train {0}; train<Level.currentRoom->trainers_in_room.size(); train++)
                                {
                                    Level.currentRoom->trainers_in_room[train]->Despawn();
                                }
                            }
                            if (!Level.currentRoom->chests_in_room.empty())
                            {
                                for (int c {0}; c<Level.currentRoom->chests_in_room.size(); c++)
                                {
                                    Level.currentRoom->chests_in_room[c]->Despawn();
                                }
                            }
                            entityHandler::getInstance().removeAllItemContainer();
                            Level.goNorth();
                            player->setPosition(Level.currentRoom->south_spawn);

                            //set to true to handle spawns later on
                            roomWasChanged = true;
                        }
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Go to the End"))
                    {
                        std::cout << "Go to a land down under" << std::endl;
                        //cleanup the current Room
                        if (!Level.currentRoom->traders_in_room.empty())
                        {
                            for (int trade {0}; trade<Level.currentRoom->traders_in_room.size(); trade++)
                            {
                                Level.currentRoom->traders_in_room[trade]->Despawn();
                            }
                        }
                        if (!Level.currentRoom->trainers_in_room.empty())
                        {
                            for (int train {0}; train<Level.currentRoom->trainers_in_room.size(); train++)
                            {
                                Level.currentRoom->trainers_in_room[train]->Despawn();
                            }
                        }
                        if (!Level.currentRoom->chests_in_room.empty())
                        {
                            for (int c {0}; c<Level.currentRoom->chests_in_room.size(); c++)
                            {
                                Level.currentRoom->chests_in_room[c]->Despawn();
                            }
                        }
                        entityHandler::getInstance().removeAllItemContainer();
                        Level.goEnd();
                        player->setPosition(Level.currentRoom->south_spawn);

                        //set to true to handle spawns later on
                        roomWasChanged = true;
                    }

                    if (ImGui::Button("Go West"))
                    {
                        if (!Level.currentLevel().isBlockadeWest())
                        {
                            std::cout << "West transition triggered." << std::endl;
                            //cleanup the current Room
                            if (!Level.currentRoom->traders_in_room.empty())
                            {
                                for (int trade {0}; trade<Level.currentRoom->traders_in_room.size(); trade++)
                                {
                                    Level.currentRoom->traders_in_room[trade]->Despawn();
                                }
                            }
                            if (!Level.currentRoom->trainers_in_room.empty())
                            {
                                for (int train {0}; train<Level.currentRoom->trainers_in_room.size(); train++)
                                {
                                    Level.currentRoom->trainers_in_room[train]->Despawn();
                                }
                            }
                            if (!Level.currentRoom->chests_in_room.empty())
                            {
                                for (int c {0}; c<Level.currentRoom->chests_in_room.size(); c++)
                                {
                                    Level.currentRoom->chests_in_room[c]->Despawn();
                                }
                            }
                            entityHandler::getInstance().removeAllItemContainer();
                            Level.goWest();
                            player->setPosition(Level.currentRoom->east_spawn);

                            //set to true to handle spawns later on
                            roomWasChanged = true;
                        }
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Go Spawn"))
                    {
                        std::cout << "The Fools Journey" << std::endl;
                        //cleanup the current Room
                        if (!Level.currentRoom->traders_in_room.empty())
                        {
                            for (int trade {0}; trade<Level.currentRoom->traders_in_room.size(); trade++)
                            {
                                Level.currentRoom->traders_in_room[trade]->Despawn();
                            }
                        }
                        if (!Level.currentRoom->trainers_in_room.empty())
                        {
                            for (int train {0}; train<Level.currentRoom->trainers_in_room.size(); train++)
                            {
                                Level.currentRoom->trainers_in_room[train]->Despawn();
                            }
                        }
                        if (!Level.currentRoom->chests_in_room.empty())
                        {
                            for (int c {0}; c<Level.currentRoom->chests_in_room.size(); c++)
                            {
                                Level.currentRoom->chests_in_room[c]->Despawn();
                            }
                        }
                        entityHandler::getInstance().removeAllItemContainer();
                        Level.goSpawn();
                        player->setPosition(Level.currentRoom->player_spawn);

                        //set to true to handle spawns later on
                        roomWasChanged = true;
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Go East"))
                    {
                        if (!Level.currentLevel().isBlockadeEast())
                        {
                            std::cout << "East transition triggered." << std::endl;
                            //cleanup the current Room
                            if (!Level.currentRoom->traders_in_room.empty())
                            {
                                for (int trade {0}; trade<Level.currentRoom->traders_in_room.size(); trade++)
                                {
                                    Level.currentRoom->traders_in_room[trade]->Despawn();
                                }
                            }
                            if (!Level.currentRoom->trainers_in_room.empty())
                            {
                                for (int train {0}; train<Level.currentRoom->trainers_in_room.size(); train++)
                                {
                                    Level.currentRoom->trainers_in_room[train]->Despawn();
                                }
                            }
                            if (!Level.currentRoom->chests_in_room.empty())
                            {
                                for (int c {0}; c<Level.currentRoom->chests_in_room.size(); c++)
                                {
                                    Level.currentRoom->chests_in_room[c]->Despawn();
                                }
                            }
                            entityHandler::getInstance().removeAllItemContainer();
                            Level.goEast();
                            player->setPosition(Level.currentRoom->west_spawn);

                            //set to true to handle spawns later on
                            roomWasChanged = true;
                        }
                    }

                    if (ImGui::Button("Go South"))
                    {
                        if (!Level.currentLevel().isBlockadeSouth())
                        {
                            std::cout << "South transition triggered." << std::endl;
                            //cleanup the current Room
                            if (!Level.currentRoom->traders_in_room.empty())
                            {
                                for (int trade {0}; trade<Level.currentRoom->traders_in_room.size(); trade++)
                                {
                                    Level.currentRoom->traders_in_room[trade]->Despawn();
                                }
                            }
                            if (!Level.currentRoom->trainers_in_room.empty())
                            {
                                for (int train {0}; train<Level.currentRoom->trainers_in_room.size(); train++)
                                {
                                    Level.currentRoom->trainers_in_room[train]->Despawn();
                                }
                            }
                            if (!Level.currentRoom->chests_in_room.empty())
                            {
                                for (int c {0}; c<Level.currentRoom->chests_in_room.size(); c++)
                                {
                                    Level.currentRoom->chests_in_room[c]->Despawn();
                                }
                            }
                            entityHandler::getInstance().removeAllItemContainer();
                            Level.goSouth();
                            player->setPosition(Level.currentRoom->north_spawn);

                            //set to true to handle spawns later on
                            roomWasChanged = true;
                        }
                    }

                    // Update loop

                    entityHandler::getInstance().updateEntities(deltaTime, *Level.currentRoom, inventoryVisible);

                    // update player rotation
                    b2Vec2 relativePos {
                    static_cast<float>(mousePosition.x) - player->getPosition().x * PPM,
                    static_cast<float>(mousePosition.y) - player->getPosition().y * PPM
                    };
                    float rotation = atan2(relativePos.y, relativePos.x);
                    player->setRotation(b2MakeRot(rotation - PI / 2));

                    // Beispiel-XP des Spielers (normalerweise kommt dies aus der Player-Klasse)
                    int playerXP = entityHandler::getInstance().getPlayer()->getExp();

                    // Im Spiel-Loop, direkt nach m_Window.clear():
                    xpText.setString("XP: " + std::to_string(playerXP));

                    if (ArrowCooldown > FPS * 1.5f)
                    {
                        arrowSpawned = false;
                        ArrowCooldown = 0;
                    }
                    else
                    {
                        ArrowCooldown += selectedClass == BARBAR ? 1 : 2; // Different cooldown based on class
                    }
                    //handle collisions
                    collisionHandler.handleCollision(m_WorldId);

                    //check player distance to doors in the room for transition
                    if (Level.currentRoom->getIsRoomCleared() && Level.currentRoom->getIsRoomLoaded())
                    {
                        if (change_cooldown > 0)
                            change_cooldown--;
                        else
                        {
                            float distanceToDoor {CHEST_OPEN_DISTANCE/2};
                            for (int i {0}; i<Level.currentRoom->door_positions.size(); i++)
                            {
                                if (b2Distance(player->getPosition(), Level.currentRoom->door_positions[i]) <= distanceToDoor)
                                {
                                    //cleanup the current Room
                                    if (!Level.currentRoom->traders_in_room.empty())
                                    {
                                        for (int trade {0}; trade<Level.currentRoom->traders_in_room.size(); trade++)
                                        {
                                            Level.currentRoom->traders_in_room[trade]->Despawn();
                                        }
                                        Level.currentRoom->traders_in_room.clear();
                                    }
                                    if (!Level.currentRoom->trainers_in_room.empty())
                                    {
                                        for (int train {0}; train<Level.currentRoom->trainers_in_room.size(); train++)
                                        {
                                            Level.currentRoom->trainers_in_room[train]->Despawn();
                                        }
                                        Level.currentRoom->trainers_in_room.clear();
                                    }
                                    if (!Level.currentRoom->chests_in_room.empty())
                                    {
                                        for (int c {0}; c<Level.currentRoom->chests_in_room.size(); c++)
                                        {
                                            Level.currentRoom->items_in_chests.clear();
                                            Level.currentRoom->item_amounts.clear();
                                            Level.currentRoom->items_in_chests.push_back(Level.currentRoom->chests_in_room[c]->getAllItems());
                                            Level.currentRoom->item_amounts.push_back(Level.currentRoom->chests_in_room[c]->getItemAmounts());
                                            Level.currentRoom->chests_in_room[c]->Despawn();
                                        }
                                        Level.currentRoom->chests_in_room.clear();
                                    }
                                    entityHandler::getInstance().removeAllItemContainer();
                                    //since there are only 4 possible positions for doors, there are only 4 possible results for the direction key
                                    int int_door_x {static_cast<int>(Level.currentRoom->door_positions[i].x)};
                                    int int_door_y {static_cast<int>(Level.currentRoom->door_positions[i].y)};
                                    int direction_key {int_door_x + int_door_y};

                                    switch (direction_key)
                                    {
                                        case (26): //North
                                            if (!Level.currentLevel().isBlockadeNorth())
                                            {
                                                std::cout << "North transition triggered." << std::endl;
                                                Level.goNorth();
                                                player->setPosition(Level.currentRoom->south_spawn);

                                                //set to true to handle spawns later on
                                                roomWasChanged = true;
                                            }
                                                break;
                                        case (16): //West
                                            if (!Level.currentLevel().isBlockadeWest())
                                            {
                                                std::cout << "West transition triggered." << std::endl;
                                                Level.goWest();
                                                player->setPosition(Level.currentRoom->east_spawn);

                                                //set to true to handle spawns later on
                                                roomWasChanged = true;
                                            }
                                        break;
                                        case (67): //East
                                            if (!Level.currentLevel().isBlockadeEast())
                                            {
                                                std::cout << "East transition triggered." << std::endl;
                                                Level.goEast();
                                                player->setPosition(Level.currentRoom->west_spawn);

                                                //set to true to handle spawns later on
                                                roomWasChanged = true;
                                            }
                                        break;
                                        case (55):
                                            if (!Level.currentLevel().isBlockadeSouth())
                                            {
                                                std::cout << "South transition triggered." << std::endl;
                                                Level.goSouth();
                                                player->setPosition(Level.currentRoom->north_spawn);

                                                //set to true to handle spawns later on
                                                roomWasChanged = true;
                                            }
                                            break;
                                    }
                                    //setting the cooldown so that the player isn't continuously teleported between rooms
                                    change_cooldown = 50;

                                    //stopping the for-loop as soon as a door has been triggered
                                    break;
                                }
                            }
                            if (Level.currentRoom->ladder_positions.size() > 0)
                            {
                                float distanceToLadder {CHEST_OPEN_DISTANCE/2};
                                if (b2Distance(player->getPosition(), Level.currentRoom->ladder_positions[0]) <= distanceToLadder)
                                {
                                    //cleanup the current Room
                                    if (!Level.currentRoom->traders_in_room.empty())
                                    {
                                        for (int trade {0}; trade<Level.currentRoom->traders_in_room.size(); trade++)
                                        {
                                            Level.currentRoom->traders_in_room[trade]->Despawn();
                                        }
                                        Level.currentRoom->traders_in_room.clear();
                                    }
                                    if (!Level.currentRoom->trainers_in_room.empty())
                                    {
                                        for (int train {0}; train<Level.currentRoom->trainers_in_room.size(); train++)
                                        {
                                            Level.currentRoom->trainers_in_room[train]->Despawn();
                                        }
                                        Level.currentRoom->trainers_in_room.clear();
                                    }
                                    if (!Level.currentRoom->chests_in_room.empty())
                                    {
                                        for (int c {0}; c<Level.currentRoom->chests_in_room.size(); c++)
                                        {
                                            Level.currentRoom->items_in_chests.clear();
                                            Level.currentRoom->item_amounts.clear();
                                            Level.currentRoom->items_in_chests.push_back(Level.currentRoom->chests_in_room[c]->getAllItems());
                                            Level.currentRoom->item_amounts.push_back(Level.currentRoom->chests_in_room[c]->getItemAmounts());
                                            Level.currentRoom->chests_in_room[c]->Despawn();
                                        }
                                        Level.currentRoom->chests_in_room.clear();
                                    }
                                    entityHandler::getInstance().removeAllItemContainer();

                                    std::cout << "new2" << std::endl;
                                    Level = levelGenerator(m_WorldId,4);
                                    player->setPosition(Level.currentRoom->player_spawn);
                                }
                            }
                        }
                    }

                    //handle events for properly loading a new room
                    if (roomWasChanged)
                    {
                        b2Vec2 temp_spawnPosition {0};

                        if (!Level.currentRoom->getIsRoomCleared())
                        {
                            for (int e {0}; e<Level.currentRoom->getNumberOfEnemySpawns(); e++)
                            {
                                temp_spawnPosition = Level.currentRoom->enemy_spawns[e];
                                if (rand() % 100 < 50)
                                {
                                    entityHandler::getInstance().createEnemy(temp_spawnPosition, enemyItems, {1}, RANGED);
                                } else
                                {
                                    entityHandler::getInstance().createEnemy(temp_spawnPosition, enemyItems, {1}, MELEE);
                                }
                            }
                        }

                        if (Level.currentRoom->traders_in_room.empty())
                        {
                            for (int trade {0}; trade<Level.currentRoom->getNumberOfTraderSpawns(); trade++)
                            {
                                temp_spawnPosition = Level.currentRoom->trader_spawns[trade];
                                entityHandler::getInstance().createItemNPC(temp_spawnPosition, "Gregor");
                                auto& neutralNPC {entityHandler::getInstance().getNPCs()};
                                Entity::itemNPC* newNPC {static_cast<Entity::itemNPC*>(neutralNPC.back().get())};
                                Level.currentRoom->traders_in_room.push_back(newNPC);
                            }
                        }

                        if (Level.currentRoom->trainers_in_room.empty())
                        {
                            for (int train {0}; train<Level.currentRoom->getNumberOfTrainerSpawns(); train++)
                            {
                                temp_spawnPosition = Level.currentRoom->trainer_spawns[train];
                                entityHandler::getInstance().createExpNPC(temp_spawnPosition, "Achilles");
                                auto& neutralNPC {entityHandler::getInstance().getNPCs()};
                                Entity::experienceNPC* newNPC {static_cast<Entity::experienceNPC*>(neutralNPC.back().get())};
                                Level.currentRoom->trainers_in_room.push_back(newNPC);
                            }
                        }

                        if (Level.currentRoom->chests_in_room.empty() && Level.currentRoom->items_in_chests.empty() && Level.currentRoom->item_amounts.empty())
                        {
                            for (int c {0}; c<Level.currentRoom->getNumberOfChestSpawns(); c++)
                            {
                                temp_spawnPosition = Level.currentRoom->chest_spawns[c];
                                entityHandler::getInstance().createItemContainer(
                                    CONTAINER_TYPE::IRON_CHEST, 10, 5, temp_spawnPosition
                                );
                                auto& containers {entityHandler::getInstance().getItemContainer()};
                                Entity::ItemContainer* newChest {containers.back().get()};
                                Level.currentRoom->chests_in_room.push_back(newChest);
                                Level.currentRoom->items_in_chests.push_back(Level.currentRoom->chests_in_room[c]->getAllItems());
                                Level.currentRoom->item_amounts.push_back(Level.currentRoom->chests_in_room[c]->getItemAmounts());
                            }
                        } else
                        {
                            for (int c {0}; c<Level.currentRoom->getNumberOfChestSpawns(); c++)
                            {
                                temp_spawnPosition = Level.currentRoom->chest_spawns[c];
                                entityHandler::getInstance().createItemContainer(
                                    CONTAINER_TYPE::IRON_CHEST, 10, 5, temp_spawnPosition
                                );
                                auto& containers {entityHandler::getInstance().getItemContainer()};
                                Entity::ItemContainer* newChest {containers.back().get()};
                                Level.currentRoom->chests_in_room.push_back(newChest);
                                Level.currentRoom->chests_in_room[c]->setAllItems(Level.currentRoom->items_in_chests[c], Level.currentRoom->item_amounts[c]);
                            }
                        }

                        roomWasChanged = false;
                    }

                    if (entityHandler::getInstance().getEnemies().empty())
                    {
                        Level.currentRoom->setIsRoomCleared(true);
                    }

                //==========================Game Calculations END============================


                    //==========================Game Rendering START===============================


                    // render loop
                    m_Window.setView(m_Window.getDefaultView());
                    m_Window.clear();
                    m_Window.draw(xpText);

                    if (Level.currentRoom->getIsRoomLoaded())
                    {
                        //Render the room with the offset to center it on screen
                        Level.currentRoom->render(m_Window, Level.currentLevel());
                    }

                    entityHandler::getInstance().render(m_Window);

                    if (inventoryVisible) //Draw all open Inventories
                    {
                        InventoryManager::drawAllOpenInventories(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                        hotbar.drawActiveSlot(m_Window, WINDOW_HEIGHT, WINDOW_WIDTH);
                        InventoryManager::drawAllItems(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                    }
                    else if (playerTraitsVisible)
                    {
                        entityHandler::getInstance().getPlayer()->renderTraits(m_Window, WINDOW_WIDTH / 5,
                                                                               WINDOW_HEIGHT / 3);
                    }
                    else //Hotbar is always visible
                    {
                        hotbar.drawSlots(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                        hotbar.drawActiveSlot(m_Window, WINDOW_HEIGHT, WINDOW_WIDTH);
                        hotbar.drawItems(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                    }

                    //==========================Game Rendering END===============================

                    //==========================GUI Rendering START===============================

                    ImGui::End();
                    ImGui::End();

                    m_Window.draw(xpText);

                    //==========================GUI Rendering END===============================
                    //==========================Game Cleanup START================================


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
                if (Level.currentRoom->getIsRoomLoaded())
                {
                    Level.currentRoom->unload();
                }

                entityHandler::destroyInstance();
                b2DestroyWorld(m_WorldId);
                break;

                //==========================Game Cleanup END================================
            }
            default:
                break;
        }
    }

    // Shutdown ImGui-SFML
    ImGui::SFML::Shutdown();
}
