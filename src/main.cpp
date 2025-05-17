// main.cpp

// ImGui-SFML integration
#include "imgui.h"
#include "imgui-SFML.h"

// SFML for rendering and window management
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Graphics/Sprite.hpp>

// Box2D physics engine
#include "box2d/box2d.h"

// Custom game components
#include "MovingItem.h"
#include "startmenu.h"

// Conversion factors
static constexpr float c_Ppm       = 30.0f;         ///< pixels per meter
static constexpr float c_DegPerRad = 57.2957795f;   ///< degrees per radian

/// Application states for main loop
enum class AppState { Menu, Settings, Credits, Game, Exit };

/**
 * @brief Entry point of the AgileCrawler application.
 * @return Exit status code (0 for success).
 */
int main()
{
    // Window dimensions
    const int c_WindowWidth  = 640;
    const int c_WindowHeight = 480;

    // Create SFML window and initialize ImGui-SFML
    sf::RenderWindow m_Window(
        sf::VideoMode(c_WindowWidth, c_WindowHeight),
        "AgileCrawler"
    );
    m_Window.setFramerateLimit(60);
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
                    while (m_Window.pollEvent(m_Event)){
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
                                 ImGuiWindowFlags_NoResize    |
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
                                 ImGuiWindowFlags_NoResize    |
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
                worldDef.gravity     = b2Vec2{0.0f, 10.0f};
                worldDef.enableSleep = false;
                b2WorldId m_WorldId  = b2CreateWorld(&worldDef);

                // Calculate physics scaling
                const float m_WidthBox2D  = c_WindowWidth  / c_Ppm;
                const float m_HeightBox2D = c_WindowHeight / c_Ppm;

                // Setup screen boundaries
                auto createBoundaries = [&]() {
                    b2BodyDef boundaryDef = b2DefaultBodyDef();
                    boundaryDef.position = b2Vec2{0.0f, 0.0f};
                    b2BodyId boundaryId = b2CreateBody(m_WorldId, &boundaryDef);

                    b2ShapeDef shapeDef = b2DefaultShapeDef();
                    shapeDef.material.friction = 0.3f;

                    std::array<b2Segment,4> edges = {{
                        b2Segment{{0, m_HeightBox2D}, {m_WidthBox2D, m_HeightBox2D}},
                        b2Segment{{0, 0},             {m_WidthBox2D, 0}},
                        b2Segment{{0, 0},             {0, m_HeightBox2D}},
                        b2Segment{{m_WidthBox2D, 0},  {m_WidthBox2D, m_HeightBox2D}}
                    }};
                    for (auto& e : edges) {
                        b2CreateSegmentShape(boundaryId, &shapeDef, &e);
                    }
                };
                createBoundaries();

                // Spawn moving item
                MovingItem m_Item;
                m_Item.Spawn(m_WorldId, b2Vec2{m_HeightBox2D, m_WidthBox2D}, 10);

                bool b_ApplyForce = false;
                sf::Clock m_GameClock;

                // Game loop
                while (m_Window.isOpen() && m_State == AppState::Game) {
                    sf::Event m_Event{};
                    while (m_Window.pollEvent(m_Event)) {
                        ImGui::SFML::ProcessEvent(m_Event);
                        if (m_Event.type == sf::Event::Closed) {
                            m_State = AppState::Exit;
                            m_Window.close();
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_GameClock.restart());

                    // Toggle force via ImGui
                    ImGui::Begin("Hello, world!");
                    if (ImGui::Button("Meow"))
                        b_ApplyForce = !b_ApplyForce;
                    ImGui::End();

                    m_Window.clear();
                    if (b_ApplyForce) {
                        b2Body_ApplyForceToCenter(m_Item.m_bodyId, {0, -100.f}, false);
                        b2Body_ApplyAngularImpulse(m_Item.m_bodyId, 10.f, false);
                        m_Item.m_sprite.setRotation(b2Body_GetRotation(m_Item.m_bodyId).c * c_DegPerRad);
                    }

                    // Sync sprite position
                    auto pos = b2Body_GetPosition(m_Item.m_bodyId);
                    m_Item.m_sprite.setPosition(pos.x * c_Ppm, pos.y * c_Ppm);
                    m_Window.draw(m_Item.m_sprite);

                    ImGui::SFML::Render(m_Window);
                    m_Window.display();

                    // Advance physics
                    b2World_Step(m_WorldId, 1.0f/60.0f, 4);
                }

                // Clean up physics
                b2DestroyWorld(m_WorldId);
                m_Item.Despawn();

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