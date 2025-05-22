//main.cpp

/*includes*/
//c++
#include <iostream>

//imgui-SFML
#include "imgui.h"
#include "imgui-SFML.h"

//SFML
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include "SFML/Graphics/Sprite.hpp"

//box2d
#include "box2d/box2d.h"

//custom
#include "MovingItem.h"
#include "Room.h"

/*Globals (manzke copy)*/
// Pixels per meter. Box2D uses metric units, so we need to define a conversion
#define PPM 30.0f
// SFML uses degrees for angles while Box2D uses radians
#define DEG_PER_RAD 57.2957795f


int main()
{
    int windowHeight = 480;
    int windowWidth = 640;
    
    //defining a world
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity = (b2Vec2) { 0.0f, 10.0f };
    worldDef.enableSleep = false;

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
    boundaryShapeDef.material.friction = 0.3f;

    // Create four edge shapes for the boundaries

    // Bottom edge
    b2Segment bottomEdge = { { 0, height_box2d }, { width_box2d, height_box2d } };
    b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &bottomEdge);

    // Top edge
    b2Segment topEdge = { { 0, 0 }, { width_box2d, 0 } };
    b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &topEdge);

    // Left edge
    b2Segment leftEdge = { { 0, 0 }, { 0, height_box2d } };
    b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &leftEdge);

    // Right edge
    b2Segment rightEdge = { { width_box2d, 0 }, { width_box2d, height_box2d } };
    b2CreateSegmentShape(boundaryId, &boundaryShapeDef, &rightEdge);
    
   //Simulating the world
    float timeStep = 1.0f / 60.0f;
    int subStepCount = 4;

    sf::RenderWindow window(sf::VideoMode(640, 480), "ImGui + SFML = <3");
    window.setFramerateLimit(60);
    ImGui::SFML::Init(window);

    sf::Clock deltaClock;

    //creating a MovingItem a la manzke
    MovingItem item = MovingItem();
    auto tmpVec = (b2Vec2) { height_box2d, width_box2d };
    item.Spawn(myWorldId, tmpVec, 10);

    //creating the default room
    Room room(myWorldId);
    //calculate offset to center the room later
    int offsetX {(windowWidth - room.room_width * room.tile_size )/ 2};
    int offsetY {(windowHeight - room.room_height * room.tile_size )/ 2};
    //load the rooms collision with position based on the offset
    room.load(offsetX, offsetY);

    //creating custom room
    int layout[11][15] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,3,3,0,0,0,0,0,0,0,0,0,3,0,1},
        {1,3,0,0,4,0,0,0,0,0,4,0,0,3,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,3,3,3,0,0,0,0,0,1},
        {1,0,4,0,0,3,0,0,0,3,0,0,4,0,2},
        {1,0,0,0,0,0,3,3,3,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,3,0,0,0,0,0,0,0,0,0,0,0,3,1},
        {1,0,3,0,0,0,0,8,0,0,0,0,3,3,1},
        {1,1,1,1,1,1,1,2,1,1,1,1,1,1,1}
    };
    Room customRoom {myWorldId, layout};

    //
    Room currentRoom {customRoom};

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            ImGui::SFML::ProcessEvent(event);

            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        ImGui::Begin("Hello, world!");
        auto meowButton { ImGui::Button("Meow") };
        static bool applyforce { false };
        if (meowButton)
        {
            std::cout << "Meow\n";
            if (applyforce)
                applyforce = false;
            else
                applyforce = true;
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

        ImGui::End();

        window.clear();

        if (currentRoom.getIsRoomLoaded()) {
            //Render the room with the offset to center it on screen
            currentRoom.render(window, offsetX, offsetY);
        }

        if (applyforce)
        {
            b2Body_ApplyForceToCenter(item.m_bodyId, (b2Vec2) { 0.0f, -100.f }, false);
            b2Body_ApplyAngularImpulse(item.m_bodyId, 10.f, false);
            item.m_sprite.setRotation(b2Body_GetRotation(item.m_bodyId).c * DEG_PER_RAD);
        }

        item.m_sprite.setPosition(b2Body_GetPosition(item.m_bodyId).x * PPM, b2Body_GetPosition(item.m_bodyId).y * PPM);
        window.draw(item.m_sprite);

        //render imgui
        ImGui::SFML::Render(window);
        //display everything
        window.display();
        //simulate physics
        b2World_Step(myWorldId, timeStep, subStepCount);
    }
    //ending the program, destructing all objects

    //destroying the created world
    std::cout << "item: " << item.bm_isSpawned << std::endl;
    item.Despawn();
    if (currentRoom.getIsRoomLoaded()) {
        currentRoom.unload();
    }
    b2DestroyWorld(myWorldId);

    ImGui::SFML::Shutdown();
}
