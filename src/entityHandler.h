//
// Created by patrik on 5/31/25.
//

#ifndef ENTITYHANDLER_H
#define ENTITYHANDLER_H
#include <memory>

#include "entities/movableEntities/Player.h"
#include "entities/movableEntities/Enemies/Enemy.h"
#include "entities/staticEntities/Experience/Experience.h"
#include "entities/staticEntities/Experience/FadingText.h"

class entityHandler
{
public:
    static entityHandler& getInstance(const b2WorldId worldId)
    {
        if (!m_instance)
            m_instance.reset(new entityHandler(worldId));

        return *m_instance;
    }

    static entityHandler& getInstance()
    {
        if (!m_instance)
            throw std::runtime_error("entithandler not instantiated");

        return *m_instance;
    }

    ~entityHandler();

    // Method to handle entity creation
    void createPlayer(const b2Vec2& position);

    void createEnemy(const b2Vec2& position);

    void createExperience(const b2Vec2& position, int expAmount);

    void createFadingText(const std::string& text, const sf::Vector2f& position,
                          const sf::Color& color);

    void updateEntities(float deltaTime);
    void removeEnemies();
    void removeEnemy(std::unique_ptr<Entity::Enemy> enemy);

    void removeExperience(Entity::Experience *experience);

    void render(sf::RenderWindow& window);

    Entity::Player *getPlayer() const;

    std::vector<std::unique_ptr<Entity::Enemy> >& getEnemies();

    std::vector<std::unique_ptr<Entity::Experience> >& getExperience();

    std::vector<std::unique_ptr<FadingText> >& getFadingTexts();

private:
    explicit entityHandler(b2WorldId worldId);
    static std::unique_ptr<entityHandler> m_instance;

    std::unique_ptr<Entity::Player> player;
    std::vector<std::unique_ptr<Entity::Enemy> > enemies;
    std::vector<std::unique_ptr<Entity::Experience> > experiences;

    std::vector<std::unique_ptr<FadingText> > fadingTexts;

    b2WorldId m_WorldId;
};


#endif //ENTITYHANDLER_H
