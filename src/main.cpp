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
static constexpr float c_Ppm       = 30.0f;      // pixels per meter
static constexpr float c_DegPerRad = 57.2957795f; // degrees per radian

// Application states
enum class AppState { Menu, Settings, Credits, Game, Exit };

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

    // Main state loop
    while (m_State != AppState::Exit)
    {
        switch (m_State)
        {
            case AppState::Menu:
            {
                // Show start menu and get choice
                StartMenu m_StartMenu(m_Window);
                int m_Choice = m_StartMenu.run();

                // 0=New, 1=Load, 2=Settings, 3=Credits, 4=Exit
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
                // Empty settings screen with Back button
                bool b_Back = false;
                sf::Clock m_SettingsClock;

                while (m_Window.isOpen() && !b_Back)
                {
                    sf::Event m_Event{};
                    while (m_Window.pollEvent(m_Event))
                    {
                        ImGui::SFML::ProcessEvent(m_Event);
                        if (m_Event.type == sf::Event::Closed)
                        {
                            m_Window.close();
                            m_State = AppState::Exit;
                            b_Back = true;
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_SettingsClock.restart());

                    // Top-left Back button
                    ImGui::Begin(
                        "Settings",
                        nullptr,
                        ImGuiWindowFlags_NoTitleBar |
                        ImGuiWindowFlags_NoResize    |
                        ImGuiWindowFlags_AlwaysAutoResize
                    );
                    if (ImGui::Button("<< Back"))
                        b_Back = true;
                    ImGui::End();

                    m_Window.clear();
                    ImGui::SFML::Render(m_Window);
                    m_Window.display();
                }

                // Return to menu
                if (m_State != AppState::Exit)
                    m_State = AppState::Menu;
                break;
            }

            case AppState::Credits:
            {
                // Empty credits screen with Back button
                bool b_Back = false;
                sf::Clock m_CreditsClock;

                while (m_Window.isOpen() && !b_Back)
                {
                    sf::Event m_Event{};
                    while (m_Window.pollEvent(m_Event))
                    {
                        ImGui::SFML::ProcessEvent(m_Event);
                        if (m_Event.type == sf::Event::Closed)
                        {
                            m_Window.close();
                            m_State = AppState::Exit;
                            b_Back = true;
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_CreditsClock.restart());

                    // Top-left Back button
                    ImGui::Begin(
                        "Credits",
                        nullptr,
                        ImGuiWindowFlags_NoTitleBar |
                        ImGuiWindowFlags_NoResize    |
                        ImGuiWindowFlags_AlwaysAutoResize
                    );
                    if (ImGui::Button("<< Back"))
                        b_Back = true;
                    ImGui::End();

                    m_Window.clear();
                    ImGui::SFML::Render(m_Window);
                    m_Window.display();
                }

                // Return to menu
                if (m_State != AppState::Exit)
                    m_State = AppState::Menu;
                break;
            }

            case AppState::Game:
            {
                // --- Initialize physics world once ---
                b2WorldDef worldDef = b2DefaultWorldDef();
                worldDef.gravity     = b2Vec2{0.0f, 10.0f};
                worldDef.enableSleep = false;
                b2WorldId m_WorldId  = b2CreateWorld(&worldDef);

                // Convert window size to physics units
                float m_WidthBox2D  = float(c_WindowWidth)  / c_Ppm;
                float m_HeightBox2D = float(c_WindowHeight) / c_Ppm;

                // Create static boundaries
                b2BodyDef boundaryDef = b2DefaultBodyDef();
                boundaryDef.position   = b2Vec2{0.0f, 0.0f};
                b2BodyId boundaryId    = b2CreateBody(m_WorldId, &boundaryDef);

                b2ShapeDef boundaryShapeDef = b2DefaultShapeDef();
                boundaryShapeDef.material.friction = 0.3f;

                b2Segment edges[4] = {
                    {{0, m_HeightBox2D}, {m_WidthBox2D, m_HeightBox2D}},
                    {{0, 0},            {m_WidthBox2D, 0}},
                    {{0, 0},            {0, m_HeightBox2D}},
                    {{m_WidthBox2D, 0}, {m_WidthBox2D, m_HeightBox2D}}
                };
                for (auto& edge : edges)
                    b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &edge);

                // Simulation parameters
                const float c_TimeStep    = 1.0f / 60.0f;
                const int   c_SubStepCount = 4;

                // Spawn moving item
                MovingItem m_Item;
                m_Item.Spawn(
                    m_WorldId,
                    b2Vec2{m_HeightBox2D, m_WidthBox2D},
                    10
                );
                bool b_ApplyForce = false;

                // Game loop
                sf::Clock m_GameClock;
                while (m_Window.isOpen() && m_State == AppState::Game)
                {
                    sf::Event m_Event{};
                    while (m_Window.pollEvent(m_Event))
                    {
                        ImGui::SFML::ProcessEvent(m_Event);
                        if (m_Event.type == sf::Event::Closed)
                        {
                            m_State = AppState::Exit;
                            m_Window.close();
                        }
                    }

                    ImGui::SFML::Update(m_Window, m_GameClock.restart());

                    // ImGui toggle force
                    ImGui::Begin("Hello, world!");
                    if (ImGui::Button("Meow"))
                        b_ApplyForce = !b_ApplyForce;
                    ImGui::End();

                    // Clear and render physics
                    m_Window.clear();
                    if (b_ApplyForce)
                    {
                        b2Body_ApplyForceToCenter(
                            m_Item.m_bodyId,
                            b2Vec2{0.0f, -100.0f},
                            false
                        );
                        b2Body_ApplyAngularImpulse(
                            m_Item.m_bodyId,
                            10.0f,
                            false
                        );
                        m_Item.m_sprite.setRotation(
                            b2Body_GetRotation(m_Item.m_bodyId).c * c_DegPerRad
                        );
                    }

                    // Update sprite position
                    b2Vec2 m_Pos = b2Body_GetPosition(m_Item.m_bodyId);
                    m_Item.m_sprite.setPosition(
                        m_Pos.x * c_Ppm,
                        m_Pos.y * c_Ppm
                    );
                    m_Window.draw(m_Item.m_sprite);

                    // Render UI and present frame
                    ImGui::SFML::Render(m_Window);
                    m_Window.display();

                    // Step physics
                    b2World_Step(m_WorldId, c_TimeStep, c_SubStepCount);
                }

                // Cleanup physics objects
                b2DestroyWorld(m_WorldId);
                m_Item.Despawn();

                // After game ends, return to menu if not exiting
                if (m_Window.isOpen() && m_State != AppState::Exit)
                    m_State = AppState::Menu;
                break;
            }

            default:
                // All states handled above
                break;
        }
    }

    // Shutdown ImGui-SFML
    ImGui::SFML::Shutdown();
    return 0;
}