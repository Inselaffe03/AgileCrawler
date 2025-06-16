//
// Created by patrik on 5/31/25.
//

#ifndef ENTITYHANDLER_H
#define ENTITYHANDLER_H
#include <memory>

#include "entities/movableEntities/Player/Player.h"
#include "entities/movableEntities/Enemies/Enemy.h"
#include "entities/movableEntities/Projectile/Projectile.h"
#include "entities/staticEntities/ItemContainer.h"
#include "entities/staticEntities/Experience/Experience.h"
#include "entities/staticEntities/Experience/FadingText.h"
#include "entities/staticEntities/NPC/neutralNPC.h"
#include "Items/StaffWeapons.h"
#include "Menus/PlayerClassMenu.h"

///
/// @brief entityHandler is a singleton class which manages all entities
/// it creates, updates, removes and renders all entities
class entityHandler
{
public:
    static entityHandler& getInstance(const b2WorldId worldId)
    {
        if (!m_instance)
        {
            m_instance.reset(new entityHandler(worldId));
        }else
        {
            m_instance->m_WorldId = worldId;
        }

        return *m_instance;
    }

    static entityHandler& getInstance()
    {
        if (!m_instance)
            throw std::runtime_error("entithandler not instantiated");

        return *m_instance;
    }

    ///
    /// Destroys the singleton instance and releases all resources.
    ///
    static void destroyInstance();

    ///
    /// @param position
    /// @param selectedClass
    /// @param hotbar
    /// creates a player at the given position
    void createPlayer(const b2Vec2& position, PlayerClass selectedClass, Inventory& hotbar);

    ///
    /// @param position
    /// creates an enemy at the given position
    void createEnemy(const b2Vec2& position, std::vector<std::shared_ptr<Item>>& _items, std::vector<int> _amounts, Entity::ENEMY_TYPE _enemyType);

    ///
    /// @param position
    /// @param expAmount
    /// creates experience at the given position with the given amount
    void createExperience(const b2Vec2& position, int expAmount);

    ///
    /// @param textd
    /// @param position
    /// @param color
    /// creates a fading text at the given position with the given color
    void createFadingText(const std::string& text, const sf::Vector2f& position,
                          const sf::Color& color);

    ///
    ///creates a projectile at the players position
    void createProjectile(b2Vec2 position, b2Rot rotation, b2Vec2 velocity = b2Vec2_zero);

    void createMagicProjectile(b2Vec2 position, b2Rot rotation, b2Vec2 velocity, const StaffWeapons *staffWeapon,
                               const std::vector<Effects>& effects);

    ///
    /// @param _inventorySize size of the itemContainers inventory
    /// @param _inventoryRowLength rowLength of the itemContainers inventory
    /// @param _position spawn position of the itemContainers in the world
    /// @param _items
    /// @param _amounts
    void createItemContainer(Entity::CONTAINER_TYPE _type, int _inventorySize, int _inventoryRowLength, b2Vec2 _position);

    void createItemContainer(Entity::CONTAINER_TYPE _type, int _inventorySize, int _inventoryRowLength,
                             b2Vec2 _position, const std::vector<std::
                                 shared_ptr<Item> >& _items, const std::vector<int>& _amounts);

    void createExpNPC(const b2Vec2& position, std::string name);
    void createItemNPC(const b2Vec2& position, std::string name);

    ///
    /// @param deltaTime
    /// updates all entities in the world
    void updateEntities(float deltaTime,Room& room ,bool inventoryVisible);

    ///
    ///removes enemies that are no longer alive
    void removeEnemies();

    ///
    /// @param experience
    /// removes experience from the world
    void removeExperience(Entity::Experience *experience);

    ///
    ///removes Projectiles that are no longer alive
    void removeProjectiles();

    ///
    /// removes all itemContainers from the world
    void removeAllItemContainer();

    void removeNPC(const Entity::neutralNPC& npc);

    /// sets the players new position in the physics world
    /// \param _position new position
    void setPlayerPosition(b2Vec2 _position);

    /// sets the players new position in the physics world
    /// \param x x coordinate in the physics world
    /// \param y y coordinate in the physics world
    void setPlayerPosition(float x, float y);

    ///
    /// @param window
    /// calls the render function of all entities
    void render(sf::RenderWindow& window);

    Entity::Player *getPlayer() const;

    std::vector<std::unique_ptr<Entity::Enemy> >& getEnemies();

    std::vector<std::unique_ptr<Entity::Experience> >& getExperience();

    std::vector<std::unique_ptr<FadingText> >& getFadingTexts();

    std::vector<std::unique_ptr<Projectile>>& getProjectiles();
    std::vector<std::unique_ptr<Entity::neutralNPC> >& getNPCs();

    std::vector<std::unique_ptr<Entity::ItemContainer>>& getItemContainer();

private:
    explicit entityHandler(b2WorldId worldId);
    static std::unique_ptr<entityHandler> m_instance;

    std::unique_ptr<Entity::Player> player;
    std::vector<std::unique_ptr<Entity::Enemy> > enemies;
    std::vector<std::unique_ptr<Entity::Experience> > experiences;
    std::vector<std::unique_ptr<Projectile>> projectiles;
    std::vector<std::unique_ptr<Entity::MovableEntity> > movableEntities;
    std::vector<std::unique_ptr<FadingText> > fadingTexts;
    std::vector<std::unique_ptr<Entity::ItemContainer> > itemContainer;
    std::vector<std::unique_ptr<Entity::neutralNPC>> npcs;

    b2WorldId m_WorldId;
};


#endif //ENTITYHANDLER_H
