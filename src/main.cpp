#include <iostream>
#include "imgui.h"
#include "imgui-SFML.h"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include "SFML/Graphics/Sprite.hpp"
#include "box2d/box2d.h"
#include "MovingItem.h"

#define PPM 30.0f
#define DEG_PER_RAD 57.2957795f

int main()
{
    sf::RenderWindow window(sf::VideoMode(1920 , 1080), "AgileCrawler");
    window.setFramerateLimit(30);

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

    // Hintergrund zentrieren
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u bgSize = backgroundTexture.getSize();
    sf::Vector2f bgScreenOffset = {
        (windowSize.x - bgSize.x) / 2.f,
        (windowSize.y - bgSize.y) / 2.f
    };
    backgroundSprite.setPosition(bgScreenOffset);
    foregroundSprite.setPosition(bgScreenOffset);

    // Init World
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity = (b2Vec2){ 0.0f, 2.5f }; // positive Y => nach unten
    b2WorldId myWorldId { b2CreateWorld(&worldDef) };

    // Hintergrundgröße in Box2D-Koordinaten
    float bgWidth = static_cast<float>(bgSize.x) / PPM;
    float bgHeight = static_cast<float>(bgSize.y) / PPM;

    // Ursprung der Welt wird auf linke obere Ecke des Sprites gelegt
    float bgX = 0.0f;
    float bgY = 0.0f;

    // Erstelle statischen Körper für Umrandung
    b2BodyDef boundaryDef = b2DefaultBodyDef();
    boundaryDef.position = (b2Vec2){ 0.0f, 0.0f };
    b2BodyId boundaryId = b2CreateBody(myWorldId, &boundaryDef);

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.material.friction = 0.3f;

    b2Segment bottom = {{ bgX, bgY + bgHeight }, { bgX + bgWidth, bgY + bgHeight }};
    b2CreateSegmentShape(boundaryId, &shapeDef, &bottom);
    b2Segment top = {{ bgX, bgY }, { bgX + bgWidth, bgY }};
    b2CreateSegmentShape(boundaryId, &shapeDef, &top);
    b2Segment left = {{ bgX, bgY }, { bgX, bgY + bgHeight }};
    b2CreateSegmentShape(boundaryId, &shapeDef, &left);
    b2Segment right = {{ bgX + bgWidth, bgY }, { bgX + bgWidth, bgY + bgHeight }};
    b2CreateSegmentShape(boundaryId, &shapeDef, &right);

    // MovingItem zentriert spawnen (in Weltkoordinaten)
    b2Vec2 centerBox2D = {
        bgX + bgWidth / 2.f,
        bgY + bgHeight / 2.f
    };

    MovingItem item;
    item.Spawn(myWorldId, centerBox2D, 10);

    ImGui::SFML::Init(window);
    sf::Clock deltaClock;

    float timeStep = 1.0f / 60.0f;
    int subStepCount = 4;
    static bool applyforce { false };

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            ImGui::SFML::ProcessEvent(event);
            if (event.type == sf::Event::Closed)
                window.close();
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        ImGui::Begin("Hello, world!");
        if (ImGui::Button("Meow")) {
            applyforce = !applyforce;
        }
        ImGui::End();

        window.clear();
        window.draw(backgroundSprite);

        if (applyforce)
        {
            b2Body_ApplyAngularImpulse(item.m_bodyId, 10.f, false);
            b2Vec2 force = { 10.f, 0.f };  // Kraft nach rechts
            b2Vec2 point = b2Body_GetPosition(item.m_bodyId);
            b2Body_ApplyForce(item.m_bodyId, force, point, false);
        }

        // Position und Rotation des Sprites aktualisieren
        b2Vec2 bodyPos = b2Body_GetPosition(item.m_bodyId);
        item.m_sprite.setRotation(b2Body_GetRotation(item.m_bodyId).c * DEG_PER_RAD);
        item.m_sprite.setPosition(
            bodyPos.x * PPM + bgScreenOffset.x,
            bodyPos.y * PPM + bgScreenOffset.y
        );

        window.draw(item.m_sprite);
        window.draw(foregroundSprite);
        ImGui::SFML::Render(window);
        window.display();
        b2World_Step(myWorldId, timeStep, subStepCount);
    }

    b2DestroyWorld(myWorldId);
    item.Despawn();
    ImGui::SFML::Shutdown();
}
