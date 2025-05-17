// main.cpp

// C++ standard library
#include <iostream>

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
static constexpr float c_Ppm            = 30.0f;   // pixels per meter
static constexpr float c_DegPerRad      = 57.2957795f; // degrees per radian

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

    // Show the start menu and retrieve user choice
    StartMenu m_StartMenu(m_Window);
    int m_Choice = m_StartMenu.run();

    // If they didn’t pick “Load Game”, close the window and quit
    if (m_Choice != 0)
    {
        m_Window.close();               // <-- actually close the SFML window
        ImGui::SFML::Shutdown();        // clean up ImGui
        return 0;                       // exit main()
    }

    // Initialize Box2D world with gravity
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity     = b2Vec2{0.0f, 10.0f};
    worldDef.enableSleep = false;
    b2WorldId m_WorldId  = b2CreateWorld(&worldDef);

    // Convert window size to Box2D world coordinates
    float m_WidthBox2D  = static_cast<float>(c_WindowWidth)  / c_Ppm;
    float m_HeightBox2D = static_cast<float>(c_WindowHeight) / c_Ppm;

    // Create static boundaries around the screen
    b2BodyDef boundaryDef = b2DefaultBodyDef();
    boundaryDef.position   = b2Vec2{0.0f, 0.0f};
    b2BodyId boundaryId    = b2CreateBody(m_WorldId, &boundaryDef);

    b2ShapeDef boundaryShapeDef = b2DefaultShapeDef();
    boundaryShapeDef.material.friction = 0.3f;

    // Define the four screen edges
    b2Segment edges[4] = {
        {{0, m_HeightBox2D}, {m_WidthBox2D, m_HeightBox2D}}, // bottom edge
        {{0, 0},             {m_WidthBox2D, 0}},            // top edge
        {{0, 0},             {0, m_HeightBox2D}},           // left edge
        {{m_WidthBox2D, 0},  {m_WidthBox2D, m_HeightBox2D}} // right edge
    };

    // Attach edges to the boundary body
    for (const auto& edge : edges)
    {
        b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &edge);
    }

    // Physics simulation parameters
    const float c_TimeStep    = 1.0f / 60.0f;
    const int   c_SubStepCount = 4;

    // Clock for tracking frame time
    sf::Clock m_DeltaClock;

    // Spawn a moving item in the world
    MovingItem m_Item;
    m_Item.Spawn(
        m_WorldId,
        b2Vec2{m_HeightBox2D, m_WidthBox2D},
        10
    );

    bool b_ApplyForce = false; // toggle to apply force each frame

    // Main game loop
    while (m_Window.isOpen())
    {
        sf::Event m_Event;
        while (m_Window.pollEvent(m_Event))
        {
            ImGui::SFML::ProcessEvent(m_Event);

            // Handle window close event
            if (m_Event.type == sf::Event::Closed)
            {
                m_Window.close();
            }
        }

        // Update ImGui frame
        ImGui::SFML::Update(m_Window, m_DeltaClock.restart());

        // Simple ImGui panel to toggle force
        ImGui::Begin("Hello, world!");
        if (ImGui::Button("Meow"))
        {
            std::cout << "Meow\n";
            b_ApplyForce = !b_ApplyForce;
        }
        ImGui::End();

        // Clear window before rendering
        m_Window.clear();

        // Apply force to the item if toggled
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

            // Rotate sprite according to physics
            m_Item.m_sprite.setRotation(
                b2Body_GetRotation(m_Item.m_bodyId).c * c_DegPerRad
            );
        }

        // Update sprite position from physics world
        b2Vec2 m_Position = b2Body_GetPosition(m_Item.m_bodyId);
        m_Item.m_sprite.setPosition(
            m_Position.x * c_Ppm,
            m_Position.y * c_Ppm
        );
        m_Window.draw(m_Item.m_sprite);

        // Render ImGui elements on top
        ImGui::SFML::Render(m_Window);

        // Display rendered frame
        m_Window.display();

        // Step physics simulation
        b2World_Step(m_WorldId, c_TimeStep, c_SubStepCount);
    }

    // Clean up Box2D world and objects
    b2DestroyWorld(m_WorldId);
    m_Item.Despawn();

    // Shutdown ImGui-SFML
    ImGui::SFML::Shutdown();

    return 0;
}
