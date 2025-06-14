//
// Created by patrik on 5/31/25.
//
#include "entityHandler.h"
#include <algorithm>
#include "entities/movableEntities/Player/Player.h"
#include "entities/movableEntities/Enemies/Enemy.h"
#include "entities/movableEntities/Enemies/meleeEnemy.h"
#include "entities/movableEntities/Player/barbarPlayer.h"
#include "entities/staticEntities/NPC/experienceNPC.h"
#include "entities/staticEntities/NPC/itemNPC.h"
#include "Menus/PlayerClassMenu.h"
#include "Inventory/InventoryManager.h"
#include "Items/ItemFactory.h"
using namespace Entity;
std::unique_ptr<entityHandler> entityHandler::m_instance = nullptr;

entityHandler::entityHandler(const b2WorldId worldId)
    : m_WorldId(worldId)
{
}

void entityHandler::destroyInstance()
{
    m_instance.reset();
}

void entityHandler::updateEntities(float deltaTime, Room& room,bool inventoryVisible)

{
    for (auto& enemy : enemies)
    {
        try
        {
            auto meleeEnemy = dynamic_cast<Entity::meleeEnemy*>(enemy.get());

            if (meleeEnemy->isSpawned() && meleeEnemy->getCurrentHp() > 0)
            {
                meleeEnemy->update();
                meleeEnemy->doAttack(getPlayer(), m_WorldId, room);
            }
        }
        catch (const std::bad_cast& e)
        {
            std::cerr << "Error casting enemy to meleeEnemy: " << e.what() << std::endl;
        }
    }

    for (auto it = fadingTexts.begin(); it != fadingTexts.end();)
    {
        if (!it->get()->update(deltaTime))
        {
            it = fadingTexts.erase(it);
        }
        else
        {
            ++it;
        }
    }

    for (auto& projectile : projectiles)
    {
        if (projectile->isSpawned())
        {
            projectile->update();
        }
    }

    // update itemContainer
    int closestContainerIndex{-1};
    float distanceToClosestContainer{CHEST_OPEN_DISTANCE};
    for (int i = 0; i < itemContainer.size(); i++)
    {
        // update if a lootbag is empty, remove it
        if (itemContainer[i]->getContainerType() == CONTAINER_TYPE::LOOTBAG &&
            CONTAINER_STATE::OPEN == itemContainer[i]->containerState &&
            itemContainer[i]->isEmpty())
        {
            itemContainer.erase(itemContainer.begin() + i);
            continue;
        }

        // find index of the closest itemContainer thats in distance
        if (itemContainer[i]->isSpawned() &&
            b2Distance(itemContainer[i]->getPosition(), player->getPosition()) < distanceToClosestContainer)
        {
            closestContainerIndex = i;
        }
    }
    if (-1 == closestContainerIndex)
    {
        InventoryManager::removeInventory(INVENTORY_TYPES::OTHER);
    } else
    {
        if (CONTAINER_STATE::CLOSED == itemContainer[closestContainerIndex]->containerState && inventoryVisible)
        {
            itemContainer[closestContainerIndex]->containerState = CONTAINER_STATE::OPEN;
            itemContainer[closestContainerIndex]->updateSprite();

            // if chest was not opened before and items has not been placed, then add random loot to itemContainer
            if (itemContainer[closestContainerIndex]->isEmpty())
            {
                // TODO hier kann noch ein etwas besserer Code zur generierung von Loot in einer Kiste rein
                itemContainer[closestContainerIndex]->setRandomItems(3);
            }
        }
        itemContainer[closestContainerIndex]->openInventory();
    }
    auto barbarPlayer = dynamic_cast<Entity::barbarPlayer*>(player.get());
    if (barbarPlayer)
    {
        barbarPlayer->update();
    }
}

Entity::Player *entityHandler::getPlayer() const
{
    return player.get();
}

std::vector<std::unique_ptr<Entity::Enemy>>& entityHandler::getEnemies()
{
    return enemies;
}

std::vector<std::unique_ptr<FadingText>>& entityHandler::getFadingTexts()
{
    return fadingTexts;
}

std::vector<std::unique_ptr<Projectile>>& entityHandler::getProjectiles()
{
    return projectiles;
}

std::vector<std::unique_ptr<Entity::ItemContainer>>& entityHandler::getItemContainer()
{
    return itemContainer;
}


std::vector<std::unique_ptr<Entity::Experience>>& entityHandler::getExperience()
{
    return experiences;
}

void entityHandler::createFadingText(const std::string& text, const sf::Vector2f& position, const sf::Color& color)
{
    fadingTexts.emplace_back(std::make_unique<FadingText>(text, position, color));
}

void entityHandler::createPlayer(const b2Vec2& position, const PlayerClass selectedClass, Inventory& hotbar)
{
    if (!player)
    {
        if (selectedClass == BARBAR)
        {
            player = std::make_unique<Entity::barbarPlayer>(100, 100, 200, "../../assets/Char_Barb_Sprite.png");

            hotbar.getEmptySlot()->setItem(ItemFactory::createItem(Items::BroadSword));

            player->getTraits()->at("Strength") += 2;
        }
        else
        {
            player = std::make_unique<Entity::barbarPlayer>(80, 80, 200, "../../assets/Char_Ranger_Sprite.png");

            hotbar.getEmptySlot()->setItem(ItemFactory::createItem(Items::Bow));
            Slot* arrowSlot {hotbar.getEmptySlot()};
            arrowSlot->setItem(ItemFactory::createItem(Items::Arrow));
            arrowSlot->setAmount(25);

            player->getTraits()->at("Charisma") += 2;
        }
        player->Spawn(m_WorldId, position);
    }
    else
    {
        std::cout << "Player already exists, respawning at new position." << std::endl;
        player->Despawn();
        player->Spawn(m_WorldId, position);
    }
}

void entityHandler::createEnemy(const b2Vec2& position, std::vector<std::shared_ptr<Item>>& _items, std::vector<int> _amounts)
{
    enemies.emplace_back(
        std::make_unique<meleeEnemy>(
            10, 10, 100, 100, 2.73f, 2.5f)
    );

    enemies.back()->Spawn(m_WorldId, position);
    enemies.back()->setDropItems(_items, _amounts);
}

void entityHandler::createExperience(const b2Vec2& position, int expAmount)
{
    experiences.emplace_back(
        std::make_unique<Experience>(expAmount)
    );

    experiences.back()->Spawn(m_WorldId, position, 1.0f);
}

void entityHandler::removeEnemies()
{
    for (auto it = enemies.begin(); it != enemies.end();)
    {
        if ((*it)->getCurrentHp() <= 0)
        {
            if ((*it)->isSpawned())
            {
                auto tmpVec = (*it)->getPosition();
                (*it)->Despawn();
                (*it)->drop(tmpVec);
            }
            it = enemies.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void entityHandler::removeExperience(Entity::Experience* experience)
{
    auto it = std::find_if(experiences.begin(), experiences.end(),
                           [experience](const std::unique_ptr<Entity::Experience>& ptr)
                           {
                               return ptr.get() == experience;
                           });

    if (it != experiences.end())
    {
        if ((*it)->isSpawned())
            (*it)->Despawn();
        experiences.erase(it);
        experiences.shrink_to_fit();
    }
}

void entityHandler::render(sf::RenderWindow& window)
{
    for (const auto& enemy : enemies)
    {
        if (auto melee = dynamic_cast<meleeEnemy*>(enemy.get()))
            melee->render(window);
        else
            enemy->render(window);
    }

    for (const auto& experience : experiences)
    {
        experience->render(window);
    }

    for (const auto& container : itemContainer)
    {
        container->render(window);
    }

    player->render(window);

    for (const auto& fadingText : fadingTexts)
    {
        fadingText->render(window);
    }

    for (auto& projectile : projectiles)
    {
        if (projectile->isSpawned())
            projectile->render(window);
    }

    for (auto& npc: npcs)
    {
        npc->render(window);
        npc->openGUI();
    }
}

void entityHandler::createProjectile()
{
    projectiles.emplace_back(
        Projectile::createAndFireFromPlayer(getPlayer()->getPosition(), getPlayer()->getRotation(), m_WorldId,
                                            "../../assets/Arrow_Sprite.png", 52, 12, 0.8f)
    );
}

void entityHandler::createItemContainer(Entity::CONTAINER_TYPE _type, int _inventorySize, int _inventoryRowLength, const b2Vec2 _position)
{
    itemContainer.emplace_back(std::make_unique<ItemContainer>(_inventorySize, _inventoryRowLength, _type));
    itemContainer.back()->Spawn(m_WorldId, _position, 2);
}

void entityHandler::createItemContainer(Entity::CONTAINER_TYPE _type, int _inventorySize, int _inventoryRowLength,
                                        const b2Vec2 _position, const std::vector<
                                            std::shared_ptr<Item> >& _items, const std::vector<int>& _amounts)
{
    itemContainer.emplace_back(std::make_unique<ItemContainer>(_inventorySize, _inventoryRowLength, _type));
    itemContainer.back()->setAllItems(_items, _amounts);
    itemContainer.back()->Spawn(m_WorldId, _position, 2);
}

void entityHandler::removeProjectiles()
{
    for (auto it = projectiles.begin(); it != projectiles.end();)
    {
        if (!(*it)->isSpawned() || (*it)->isTimeExceeded())
        {
            if ((*it)->isSpawned())
            {
                (*it)->Despawn();
                it = projectiles.erase(it);
            }
        }
        else
        {
            ++it;
        }
    }
    projectiles.shrink_to_fit();
}

void entityHandler::removeAllItemContainer()
{
    itemContainer.clear();
}

void entityHandler::createExpNPC(const b2Vec2& position, std::string name)
{
    npcs.emplace_back(std::make_unique<experienceNPC>(name));
    npcs.back()->Spawn(m_WorldId, position, 1.5f);
}

void entityHandler::createItemNPC(const b2Vec2& position, std::string name)
{
    npcs.emplace_back(std::make_unique<itemNPC>(name));
    npcs.back()->Spawn(m_WorldId, position, 1.5f);
}

void entityHandler::removeNPC(const neutralNPC& npc)
{
    auto it = std::find_if(npcs.begin(), npcs.end(),
                           [&npc](const std::unique_ptr<Entity::neutralNPC>& ptr)
                           {
                               return ptr.get() == &npc;
                           });

    if (it != npcs.end())
    {
        if ((*it)->isSpawned())
            (*it)->Despawn();

        npcs.erase(it);
        npcs.shrink_to_fit();
    }
}

std::vector<std::unique_ptr<Entity::neutralNPC> >& entityHandler::getNPCs()
{
    return npcs;
}

void entityHandler::setPlayerPosition(b2Vec2 _position) {
    player->setPosition(_position);
}

void entityHandler::setPlayerPosition(float x, float y) {
    player->setPosition({x, y});
}
