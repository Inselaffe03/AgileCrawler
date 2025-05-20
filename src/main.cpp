#include <iostream>
#include <cstdlib>


//imgui-SFML integration
#include "imgui.h"
#include "imgui-SFML.h"

// SFML for rendering and window management
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Graphics/Sprite.hpp>

// Box2D physics engine
#include "SFML/Graphics/Sprite.hpp"
#include "box2d/box2d.h"

//custom
#include "entities/movableEntities/Player.h"
#include "Constants.h"
#include "startmenu.h"

/// Application states for main loop
enum class AppState { Menu, Settings, Credits, Game, Exit };

/**
 * @brief Entry point of the AgileCrawler application.
 * @return Exit status code (0 for success).
 */
int main() {
    // Create SFML window and initialize ImGui-SFML
    sf::RenderWindow m_Window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "AgileCrawler"
    );
    m_Window.setFramerateLimit(FPS);
    ImGui::SFML::Init(m_Window);

    // Assets Loading for Background

    sf::Texture backgroundTexture;
    sf::Texture foreroundTexture;

    if (!backgroundTexture.loadFromFile("../../assets/Background.jpg")) {
        std::cerr << "Fehler beim Laden des Hintergrundbildes!" << std::endl;
    }
    if (!foreroundTexture.loadFromFile("../../assets/Wall_Background.png")) {
        std::cerr << "Fehler beim Laden des Vordergrundbildes!" << std::endl;
    }

    sf::Sprite backgroundSprite;
    sf::Sprite foregroundSprite;
    backgroundSprite.setTexture(backgroundTexture);
    foregroundSprite.setTexture(foreroundTexture);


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

            case AppState::Settings: {
                // Empty settings screen with back button
                bool b_Back = false;
                sf::Clock m_SettingsClock;

                while (m_Window.isOpen() && !b_Back) {
                    sf::Event m_Event{};
                    while (m_Window.pollEvent(m_Event)) {
                        ImGui::SFML::ProcessEvent(m_Event);
                        if (m_Event.type == sf::Event::Closed) {
                            m_State = AppState::Exit;
                            m_Window.close();
                            b_Back = true;
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_SettingsClock.restart());

                    // Render Settings UI
                    ImGui::Begin("Settings",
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

            case AppState::Game: {
                // Initialize Box2D world
                b2WorldDef worldDef = b2DefaultWorldDef();
                worldDef.gravity = b2Vec2{0, 0};
                worldDef.enableSleep = false;
                b2WorldId m_WorldId{b2CreateWorld(&worldDef)};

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

                    std::array<b2Segment, 4> edges = {{
                                                              b2Segment{{0,            m_HeightBox2D},
                                                                        {m_WidthBox2D, m_HeightBox2D}},
                                                              b2Segment{{0,            0},
                                                                        {m_WidthBox2D, 0}},
                                                              b2Segment{{0, 0},
                                                                        {0, m_HeightBox2D}},
                                                              b2Segment{{m_WidthBox2D, 0},
                                                                        {m_WidthBox2D, m_HeightBox2D}}
                                                      }};
                    for (auto &e: edges) {
                        b2CreateSegmentShape(boundaryId, &shapeDef, &e);
                    }
                };
                createBoundaries();

                float timeStep = 1.0f / 60.0f;
                int subStepCount = 4;

                sf::Clock m_GameClock;

                //creating a MovingItem a la manzke
                Player player = Player();
                player.Spawn(m_WorldId, {rand() % 640 / 30.0f, rand() % 480 / 30.0f}, 10);

                sf::Vector2i mousePosition;

                while (m_Window.isOpen()) {
                    sf::Event event;
                    while (m_Window.pollEvent(event)) {
                        if (event.type == sf::Event::KeyPressed) {
                            if (event.key.code == sf::Keyboard::W) {
                                player.setLinearVelocity(player.getLinearVelocity().x, -PLAYER_SPEED);
                            }
                            if (event.key.code == sf::Keyboard::A) {
                                player.setLinearVelocity(-PLAYER_SPEED, player.getLinearVelocity().y);
                            }
                            if (event.key.code == sf::Keyboard::S) {
                                player.setLinearVelocity(player.getLinearVelocity().x, PLAYER_SPEED);
                            }
                            if (event.key.code == sf::Keyboard::D) {
                                player.setLinearVelocity(PLAYER_SPEED, player.getLinearVelocity().y);
                            }
                        }
                        if (event.type == sf::Event::KeyReleased) {
                            if (event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::S) {
                                player.setLinearVelocity(player.getLinearVelocity().x, 0);
                            }
                            if (event.key.code == sf::Keyboard::A || event.key.code == sf::Keyboard::D) {
                                player.setLinearVelocity(0, player.getLinearVelocity().y);
                            }
                        }
                        if (event.type == sf::Event::MouseMoved) {
                            mousePosition = sf::Mouse::getPosition(m_Window);
                        }
                        // close event
                        if (event.type == sf::Event::Closed) {
                            m_State = AppState::Exit;
                            m_Window.close();
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_GameClock.restart());

                    ImGui::Begin("Hello, world!");
                    ImGui::End();

                    // Update loop
                    player.update();
                    // update player rotation
                    b2Vec2 relativePos{mousePosition.x - player.getPosition().x * PPM,
                                       mousePosition.y - player.getPosition().y * PPM};
                    float rotation = atan2(relativePos.y, relativePos.x);
                    player.setRotation(b2MakeRot(rotation + PI / 2));

                    // render loop
                    m_Window.clear();
                    m_Window.draw(backgroundSprite);
                    player.render(m_Window);

                    //render imgui
                    ImGui::SFML::Render(m_Window);
                    //display everything
                    m_Window.display();
                    //simulate physics
                    b2World_Step(m_WorldId, timeStep, subStepCount);
                }

                //ending the program, destructing all objects
                //destroying the created world
                b2DestroyWorld(m_WorldId);
                std::cout << "player: " << player.bm_isSpawned << std::endl;
                player.Despawn();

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
    return 0;
}