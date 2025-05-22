//main.cpp

/*includes*/
//c++
#include <iostream>
#include <cstdlib>


//imgui-SFML
#include "imgui.h"
#include "imgui-SFML.h"

//SFML
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>

//box2d
#include "box2d/box2d.h"

//custom
#include "entities/movableEntities/MovableEntity.h"
#include "entities/movableEntities/Player.h"
#include "Constants.h"
#include "entities/movableEntities/Enemies/meleeEnemy.h"
#include "entities/staticEntities/Experience.h"


int main()
{
    std::vector<Experience> experiences;
    int windowHeight = 480;
    int windowWidth = 640;

    //defining a world
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.enableSleep = false;
    worldDef.gravity = { 0, 0 };

    //creating the defined world
    b2WorldId myWorldId { b2CreateWorld(&worldDef) };

    // Convert window dimensions to Box2D coordinates
    float width_box2d = windowWidth / PPM;
    float height_box2d = windowHeight / PPM;

    /* screen boundaries */
    // Create static body for boundaries
    b2BodyDef boundaryDef = b2DefaultBodyDef();
    boundaryDef.position = (b2Vec2) { 0.0f, 0.0f }; // Position at origin
    b2BodyId boundaryId = b2CreateBody(myWorldId, &boundaryDef);

    // Define boundary shape properties
    b2ShapeDef boundaryShapeDef = b2DefaultShapeDef();

    // Create four edge shapes for the boundaries

    // Bottom edge
    b2Segment bottomEdge = {
    { 0, height_box2d },
    { width_box2d, height_box2d }
    };
    b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &bottomEdge);

    // Top edge
    b2Segment topEdge = {
    { 0, 0 },
    { width_box2d, 0 }
    };
    b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &topEdge);

    // Left edge
    b2Segment leftEdge = {
    { 0, 0 },
    { 0, height_box2d }
    };
    b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &leftEdge);

    // Right edge
    b2Segment rightEdge = {
    { width_box2d, 0 },
    { width_box2d, height_box2d }
    };
    b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &rightEdge);

    //Simulating the world
    float timeStep = 1.0f / 60.0f;
    int subStepCount = 4;

    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "AgileCrawler");
    window.setKeyRepeatEnabled(false);
    window.setFramerateLimit(60);
    ImGui::SFML::Init(window);

    sf::Clock deltaClock;

    //creating a MovingItem a la manzke
    Player player = Player();
    player.Spawn(myWorldId, { rand() % 640 / 30.0f, rand() % 480 / 30.0f }, 10);

    meleeEnemy meleeEnemy { "../../assets/testsprite_player.png", 0, 0, 82, 34, 10, 10, 100, 100 };
    meleeEnemy.Spawn(myWorldId, { rand() % 640 / 30.0f, rand() % 480 / 30.0f }, 10);

    sf::Vector2i mousePosition;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            ImGui::SFML::ProcessEvent(event); //!! wichtig, damit die imgui nutzung möglich ist!!!

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::W)
                {
                    player.setLinearVelocity(player.getLinearVelocity().x, -PLAYER_SPEED);
                }
                if (event.key.code == sf::Keyboard::A)
                {
                    player.setLinearVelocity(-PLAYER_SPEED, player.getLinearVelocity().y);
                }
                if (event.key.code == sf::Keyboard::S)
                {
                    player.setLinearVelocity(player.getLinearVelocity().x, PLAYER_SPEED);
                }
                if (event.key.code == sf::Keyboard::D)
                {
                    player.setLinearVelocity(PLAYER_SPEED, player.getLinearVelocity().y);
                }
            }
            if (event.type == sf::Event::KeyReleased)
            {
                if (event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::S)
                {
                    player.setLinearVelocity(player.getLinearVelocity().x, 0);
                }
                if (event.key.code == sf::Keyboard::A || event.key.code == sf::Keyboard::D)
                {
                    player.setLinearVelocity(0, player.getLinearVelocity().y);
                }
            }
            if (event.type == sf::Event::MouseMoved)
            {
                mousePosition = sf::Mouse::getPosition(window);
            }
            // close event
            if (event.type == sf::Event::Closed)
                window.close();
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        ImGui::Begin("Hello, world!", nullptr, ImGuiWindowFlags_None);
        if (ImGui::Button("Attack Enemy")) {
            // When button is clicked, damage the enemy
            meleeEnemy.setCurrentHp(meleeEnemy.getCurrentHp() - 10);
            std::cout << "Enemy HP: " << meleeEnemy.getCurrentHp() << std::endl;
        }
        // Display enemy health
        ImGui::Text("Enemy Health: %d/%d", meleeEnemy.getCurrentHp(), meleeEnemy.getMaxHp());
        ImGui::End();

        if (meleeEnemy.getCurrentHp() <= 0)
        {
            if (meleeEnemy.bm_isSpawned)
            {
                b2Vec2 tmpVec = meleeEnemy.getPosition();
                meleeEnemy.Despawn();
                meleeEnemy.drop(experiences, tmpVec);
            }
        }

        for (auto& exp: experiences)
        {
            if (!exp.bm_isSpawned)
            {
                auto tmp = exp.getPositionStart();
                exp.Spawn(myWorldId, tmp, 10);
            }
        }

        // Update loop
        player.update();
        // update player rotation
        b2Vec2 relativePos {
        mousePosition.x - player.getPosition().x * PPM, mousePosition.y - player.getPosition().y * PPM
        };
        float rotation = atan2(relativePos.y, relativePos.x);
        player.setRotation(b2MakeRot(rotation + PI / 2));

        if (meleeEnemy.getCurrentHp() > 0)
        {
            meleeEnemy.update(player);
            meleeEnemy.updateRot(player.getPosition());
        }

        // render loop
        window.clear();

        player.render(window);

        if (meleeEnemy.getCurrentHp() > 0)
            meleeEnemy.render(window);

        for (auto& exp: experiences)
        {
            exp.render(window);
        }
        //render imgui
        ImGui::SFML::Render(window);
        //display everything
        window.display();
        //simulate physics
        b2World_Step(myWorldId, timeStep, subStepCount);
    }

    //ending the program, destructing all objects
    //destroying the created world
    std::cout << "player: " << player.bm_isSpawned << std::endl;
    if (player.bm_isSpawned)
        player.Despawn();

    b2DestroyWorld(myWorldId);
    ImGui::SFML::Shutdown();
}
