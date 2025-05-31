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

//box2d
#include "box2d/box2d.h"

//custom
#include "entities/movableEntities/Player.h"
#include "Constants.h"
#include "startmenu.h"
#include "Settings/SettingsMenu.h"
#include "InputHandler.h"
#include "entities/movableEntities/Enemies/meleeEnemy.h"
#include "Room.h"
#include "Inventory/PlayerInventory.h"
#include "Items/Item.h"
#include "Inventory/Inventory.h"
#include "Inventory/InventoryManager.h"
#include "Inventory/Slot.h"
#include "Items/ExampleItem.h"
#include "entities/staticEntities/Experience/Experience.h"
#include "entities/staticEntities/Experience/FadingText.h"

using namespace Entity;

/// Application states for main loop
enum class AppState
{
    Menu, Settings, Credits, Game, Exit
};

/**
 * @brief Entry point of the AgileCrawler application.
 * @return Exit status code (0 for success).
 */
int main()
{
    // Create SFML window and initialize ImGui-SFML
    sf::RenderWindow m_Window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "AgileCrawler", sf::Style::Close
    );
    m_Window.setFramerateLimit(FPS);
    ImGui::SFML::Init(m_Window);


    AppState m_State = AppState::Menu;

    // Main state machine loop
    while (m_State != AppState::Exit)
    {
        switch (m_State)
        {
            case AppState::Menu:
            {
                // Display Start Menu and capture choice
                StartMenu m_StartMenu(m_Window);
                const int m_Choice = m_StartMenu.run();

                // Map choices to states
                // 0=NewGame,1=LoadGame -> Game
                // 2=Settings -> Settings, 3=Credits -> Credits, else Exit
                if (m_Choice == 0 || m_Choice == 1)
                    m_State = AppState::Game;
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
                    }

                    ImGui::SFML::Update(m_Window, m_CreditsClock.restart());

                    // Render Credits UI
                    ImGui::Begin("Credits",
                                 nullptr,
                                 ImGuiWindowFlags_NoTitleBar |
                                 ImGuiWindowFlags_NoResize |
                                 ImGuiWindowFlags_AlwaysAutoResize);
                    if (ImGui::Button("<< Back"))
                        b_Back = true;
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

            case AppState::Game:
            {
                // Initialize Box2D world
                b2WorldDef worldDef = b2DefaultWorldDef();
                worldDef.gravity = b2Vec2 { 0, 0 };
                worldDef.enableSleep = false;
                b2WorldId m_WorldId { b2CreateWorld(&worldDef) };


                //creating the default room
                Room room(m_WorldId);
                //calculate offset to center the room later
                int offsetX { (WINDOW_WIDTH - room.room_width * room.tile_size) / 2 };
                int offsetY { (WINDOW_HEIGHT - room.room_height * room.tile_size) / 2 };
                //load the rooms collision with position based on the offset
                room.load(offsetX, offsetY);

                //creating custom room
                int layout[ROOM_HEIGHT][ROOM_WIDTH] = {
                { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
                { 1, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 1 },
                { 1, 3, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 3, 1 },
                { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                { 1, 0, 4, 0, 0, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 3, 0, 0, 4, 0, 1 },
                { 1, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 1 },
                { 1, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1 },
                { 1, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                { 1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1 },
                { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                { 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2 },
                { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                { 1, 3, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 3, 1 },
                { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 1 },
                { 1, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 4, 0, 1 },
                { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 1 },
                { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1 },
                { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                { 1, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 1 },
                { 1, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 1 },
                { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
                };
                Room customRoom { m_WorldId, layout };

                //
                Room currentRoom { customRoom };

                // Calculate physics scaling
                const float m_WidthBox2D = WINDOW_WIDTH / PPM;
                const float m_HeightBox2D = WINDOW_HEIGHT / PPM;

                // Setup screen boundaries
                auto createBoundaries = [&]()
                {
                    b2BodyDef boundaryDef = b2DefaultBodyDef();
                    boundaryDef.position = b2Vec2 { 0.0f, 0.0f };
                    b2BodyId boundaryId = b2CreateBody(m_WorldId, &boundaryDef);

                    b2ShapeDef shapeDef = b2DefaultShapeDef();
                    shapeDef.material.friction = 0.3f;

                    std::array<b2Segment, 4> edges = {
                    b2Segment {
                    { 0, m_HeightBox2D },
                    { m_WidthBox2D, m_HeightBox2D }
                    },
                    b2Segment {
                    { 0, 0 },
                    { m_WidthBox2D, 0 }
                    },
                    b2Segment {
                    { 0, 0 },
                    { 0, m_HeightBox2D }
                    },
                    b2Segment {
                    { m_WidthBox2D, 0 },
                    { m_WidthBox2D, m_HeightBox2D }
                    }
                    };
                    for (auto& e: edges)
                    {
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
                InputHandler::Instance()->bindKey(Settings::get().attackKey);

                std::vector<std::unique_ptr<Enemy::Enemy>> enemies;
                std::vector<Experience> experiences;
                std::vector<FadingText> fadingTexts;

                //creating a MovingItem a la manzke
                Player player = Player(100, 100, 0);
                player.Spawn(m_WorldId, { rand() % WINDOW_WIDTH / PPM, rand() % WINDOW_HEIGHT / PPM });

                auto enemy1 = std::make_unique<Enemy::meleeEnemy>("../../assets/testsprite_player.png", 0, 0, 82, 34,
                                                                  1.5f, 10, 100, 100, 100, 3.5f, 2.5f);
                enemy1->Spawn(m_WorldId, { rand() % 640 / 30.0f, rand() % 480 / 30.0f });
                enemy1->equipWeapon(m_WorldId);
                enemies.push_back(std::move(enemy1));

                //creating an Inventory
                Inventory hotbar(5, 5, INVENTORY_TYPES::HOTBAR);

                PlayerInventory inventory(10, 5, INVENTORY_TYPES::PLAYER_INVENTORY);
                bool inventoryVisible = false;

                //Test Item for the inventory
                ExampleItem item1 { 1, "item1" };
                ExampleItem item2 { 1, "item2" };
                ExampleItem item3 { 1, "item3" };
                inventory.getSlot(0).setItem(item1);
                inventory.getSlot(0).setAmount(1);
                inventory.getSlot(1).setItem(item2);
                inventory.getSlot(1).setAmount(2);
                inventory.getSlot(2).setItem(item3);
                inventory.getSlot(2).setAmount(3);

                //Example Chest
                //Create Inventory as not opened
                Inventory exampleChest(15, 5, INVENTORY_TYPES::NOT_OPENED);
                //Change to OTHER if opened
                //InventoryManager::addOrSetInventory(&exampleChest, INVENTORY_TYPES::OTHER);
                //Remove again if closed or call Destructor
                //InventoryManager::removeInventory(INVENTORY_TYPES::OTHER);


                sf::Vector2i mousePosition;

                while (m_Window.isOpen())
                {
                    float deltaTime { m_GameClock.restart().asSeconds() };
                    sf::Event event;

                    ImGui::SFML::ProcessEvent(event);

                    while (m_Window.pollEvent(event))
                    {
                        InputHandler::Instance()->updateReleases(event);

                        // close event
                        if (event.type == sf::Event::Closed)
                        {
                            m_State = AppState::Exit;
                            m_Window.close();
                        }
                        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::I)
                        {
                            inventoryVisible = !inventoryVisible;
                        }
                    }
                    ImGui::SFML::Update(m_Window, m_GameClock.restart());

                    // Death Screen
                    if (player.getHp() <= 0)
                    {
                        int result = Player::renderDeathScreen(m_Window);
                        if (result == 1)
                        {
                            m_State = AppState::Menu;
                            break;
                        }
                        if (result == 2)
                        {
                            m_State = AppState::Game;
                            break;
                        }

                        continue;
                    }

                    // Up-Down Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveForwardKey))
                    {
                        player.setLinearVelocity({ player.getLinearVelocity().x, -PLAYER_SPEED });
                    }
                    else if (InputHandler::Instance()->keyDown(Settings::get().moveBackwardKey))
                    {
                        player.setLinearVelocity({ player.getLinearVelocity().x, PLAYER_SPEED });
                    }
                    else
                    {
                        player.setLinearVelocity({ player.getLinearVelocity().x, 0 });
                    }
                    // Left-Right Movement
                    if (InputHandler::Instance()->keyDown(Settings::get().moveRightKey))
                    {
                        player.setLinearVelocity({ PLAYER_SPEED, player.getLinearVelocity().y });
                    }
                    else if (InputHandler::Instance()->keyDown(Settings::get().moveLeftKey))
                    {
                        player.setLinearVelocity({ -PLAYER_SPEED, player.getLinearVelocity().y });
                    }
                    else
                    {
                        player.setLinearVelocity({ 0, player.getLinearVelocity().y });
                    }

                    if (InputHandler::Instance()->keyPress(Settings::get().attackKey))
                    {
                        for (auto& enemy: enemies)
                        {
                        }
                        std::cout << "attack" << std::endl;
                    }

                    // Rotation
                    mousePosition = InputHandler::Instance()->getMousePosition(m_Window);

                    ImGui::Begin("Hello, world!");
                    ImGui::Begin("Hello, world!", nullptr, ImGuiWindowFlags_None);

                    if (ImGui::Button("Attack Enemy"))
                    {
                        // When button is clicked, damage the enemies
                        for (auto& enemy: enemies)
                        {
                            enemy->damage(10, fadingTexts);
                            std::cout << "Enemy HP: " << enemy->getCurrentHp() << std::endl;
                        }
                    }

                    if (ImGui::Button("Attack Player"))
                    {
                        player.damage(10, fadingTexts);
                        std::cout << "Player HP: " << player.getHp() << std::endl;
                    }

                    if (ImGui::Button("Load Room"))
                    {
                        if (!currentRoom.getIsRoomLoaded())
                        {
                            currentRoom.load(offsetX, offsetY);
                            currentRoom.setIsRoomLoaded(true);
                        }
                    }

                    if (ImGui::Button("Unload Room"))
                    {
                        if (currentRoom.getIsRoomLoaded())
                        {
                            currentRoom.unload();
                            currentRoom.setIsRoomLoaded(false);
                        }
                    }

                    // Display enemy health
                    for (auto& enemy: enemies)
                    {
                        ImGui::Text("Enemy Health: %d/%d", enemy->getCurrentHp(), enemy->getMaxHp());
                    }
                    ImGui::End();

                    ImGui::End();

                    for (int i = enemies.size() - 1; i >= 0; --i)
                    {
                        auto& enemy = enemies[i];

                        if (enemy->getCurrentHp() <= 0)
                        {
                            if (enemy->bm_isSpawned)
                            {
                                b2Vec2 tmpVec = enemy->getPosition();
                                enemy->Despawn();
                                enemy->drop(experiences, tmpVec);
                                enemies.erase(enemies.begin() + i);
                            }
                        }
                    }

                    for (auto& exp: experiences)
                    {
                        if (!exp.bm_isSpawned)
                        {
                            auto tmp = exp.getPositionStart();
                            exp.Spawn(m_WorldId, tmp, 10);
                        }
                    }

                    // Update loop
                    player.update();
                    // update player rotation
                    b2Vec2 relativePos {
                    static_cast<float>(mousePosition.x) - player.getPosition().x * PPM,
                    static_cast<float>(mousePosition.y) - player.getPosition().y * PPM
                    };
                    float rotation = atan2(relativePos.y, relativePos.x);
                    player.setRotation(b2MakeRot(rotation - PI / 2));

                    for (auto& enemy: enemies)
                    {
                        if (enemy->getCurrentHp() > 0)
                        {
                            enemy->update();
                            enemy->updateRot(player.getPosition());
                            enemy->doAttack(player);
                        }
                    }

                    InputHandler::Instance()->update();

                    for (auto it = fadingTexts.begin(); it != fadingTexts.end();)
                    {
                        if (!it->update(deltaTime))
                        {
                            it = fadingTexts.erase(it);
                        }
                        else
                        {
                            ++it;
                        }
                    }
                    // render loop
                    m_Window.clear();
                    if (currentRoom.getIsRoomLoaded())
                    {
                        //Render the room with the offset to center it on screen
                        currentRoom.render(m_Window, offsetX, offsetY);
                    }
                    player.render(m_Window);

                    for (auto& enemy: enemies)
                    {
                        if (enemy->getCurrentHp() > 0)
                        {
                            enemy->render(m_Window);
                        }
                    }

                    for (auto& exp: experiences)
                    {
                        exp.render(m_Window);
                    }

                    if (inventoryVisible) //Draw all open inventories
                    {
                        InventoryManager::drawAllOpenInventories(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                    }
                    else //Hotbar is always visible
                    {
                        hotbar.drawSlots(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                        hotbar.drawItems(m_Window, event, WINDOW_HEIGHT, WINDOW_WIDTH);
                    }

                    //hit events box2d
                    b2ContactEvents contactEvents = b2World_GetContactEvents(m_WorldId);

                    for (int i = 0; i < contactEvents.beginCount; ++i)
                    {
                        b2ContactBeginTouchEvent *beginEvent = contactEvents.beginEvents + i;

                        auto userDataA { b2Shape_GetUserData(beginEvent->shapeIdA) };
                        auto userDataB { b2Shape_GetUserData(beginEvent->shapeIdB) };

                        if (userDataA == &player || userDataB == &player)
                        {
                            StaticEntity *otherEntity = nullptr;
                            if (userDataA == &player)
                                otherEntity = static_cast<StaticEntity *>(userDataB);
                            else
                                otherEntity = static_cast<StaticEntity *>(userDataA);

                            for (auto it = experiences.begin(); it != experiences.end(); ++it)
                            {
                                if (otherEntity == &(*it))
                                {
                                    player.addExp(it->getExp());
                                    // Create fading text
                                    fadingTexts.emplace_back(
                                        std::to_string(it->getExp()),
                                        sf::Vector2f(it->getPosition().x * PPM, it->getPosition().y * PPM)
                                    );

                                    it->Despawn();
                                    experiences.erase(it);
                                    break;
                                }
                            }
                        }
                    }
                    for (auto& text: fadingTexts)
                    {
                        text.render(m_Window);
                    }
                    //render imgui
                    ImGui::SFML::Render(m_Window);
                    //display everything
                    m_Window.display();
                    //simulate physics
                    b2World_Step(m_WorldId, timeStep, subStepCount);
                }

                //ending the program, destructing all objects
                //destroying the created world
                if (currentRoom.getIsRoomLoaded())
                {
                    currentRoom.unload();
                }

                std::cout << "player: " << player.bm_isSpawned << std::endl;
                player.Despawn();

                for (auto& enemy: enemies)
                    enemy->Despawn();

                b2DestroyWorld(m_WorldId);
                break;
            }
            default:
                break;
        }
    }

    // Shutdown ImGui-SFML
    ImGui::SFML::Shutdown();
}
