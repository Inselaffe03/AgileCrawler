//
// Created by patrik on 5/31/25.
//
#include "entityHandler.h"
#include <algorithm>
#include "entities/movableEntities/Player/Player.h"
#include "entities/movableEntities/Enemies/Enemy.h"
#include "entities/movableEntities/Enemies/meleeEnemy.h"
#include "entities/movableEntities/Enemies/rangedEnemy.h"
#include "entities/staticEntities/NPC/experienceNPC.h"
#include "entities/staticEntities/NPC/itemNPC.h"
#include "Menus/PlayerClassMenu.h"
#include "Inventory/InventoryManager.h"
#include "Items/ItemFactory.h"
#include "Items/StaffWeapons.h"
#include "Settings/AudioManager.h"
#include "Settings/Settings.h"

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
    for (auto& enemy: enemies)
    {
        enemy->updateEffects();
        enemy->doAttack(getPlayer(), m_WorldId, room);
        enemy->update(deltaTime);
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

    for (auto& projectile: projectiles)
    {
        if (projectile->isSpawned())
        {
            projectile->update(deltaTime);
        }
    }

    // update itemContainer
    int closestContainerIndex { -1 };
    float distanceToClosestContainer { CHEST_OPEN_DISTANCE };
    for (int i = 0; i < itemContainer.size(); i++)
    {
        auto const& container = itemContainer[i];

        // update if a lootbag is empty, remove it
        if (container->getContainerType() == CONTAINER_TYPE::LOOTBAG &&
            container->containerState == CONTAINER_STATE::OPEN &&
            container->isEmpty() &&
            container->wasOpenedByPlayer)
        {
            itemContainer.erase(itemContainer.begin() + i);
            --i;
            continue;
        }

        // find index of the closest itemContainer thats in distance
        if (container->isSpawned())
        {
            float distance = b2Distance(container->getPosition(), player->getPosition());

            if (distance < distanceToClosestContainer)
            {
                closestContainerIndex = i;
                distanceToClosestContainer = distance;
            }
        }
    }


    if (closestContainerIndex != -1 && inventoryVisible)
    {
        auto const& container = itemContainer[closestContainerIndex];

        if (container->containerState == CONTAINER_STATE::CLOSED)
        {
            container->wasOpenedByPlayer = true;
            container->containerState = CONTAINER_STATE::OPEN;
            container->updateSprite();

            if (container->isEmpty())
            {
                int itemCount { 3 };
                if (player->hasEffect(effectType::LUCK))
                {
                    static std::random_device rd;
                    static std::mt19937 gen(rd());
                    static std::uniform_real_distribution<> dis(0.0, 1.0);

                    if (dis(gen) < 0.20)
                    {
                        itemCount = 4;
                    }
                }
                container->setRandomItems(itemCount); // optionally generate loot
            }

            if (container->getContainerType() == CONTAINER_TYPE::LOOTBAG)
                AudioManager::getInstance().playSound("chest_open"); // same sound as chest
            else
                AudioManager::getInstance().playSound("chest_open");
        }

        container->openInventory();
    }
    else
    {
        InventoryManager::removeInventory(INVENTORY_TYPES::OTHER);
    }

    player->updateEffects();
    player->update(deltaTime);
}

Entity::Player *entityHandler::getPlayer() const
{
    return player.get();
}

std::vector<std::unique_ptr<Entity::Enemy> >& entityHandler::getEnemies()
{
    return enemies;
}

std::vector<std::unique_ptr<FadingText> >& entityHandler::getFadingTexts()
{
    return fadingTexts;
}

std::vector<std::unique_ptr<Projectile> >& entityHandler::getProjectiles()
{
    return projectiles;
}

std::vector<std::unique_ptr<Entity::ItemContainer> >& entityHandler::getItemContainer()
{
    return itemContainer;
}


std::vector<std::unique_ptr<Entity::Experience> >& entityHandler::getExperience()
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
            player = std::make_unique<Entity::Player>(100, 100, 50, 50, 200, "../../assets/Char_Barb_Sprite.png");

            hotbar.getEmptySlot()->setItem(ItemFactory::createItem(Items::BroadSword));

            player->getTraits()->at("Strength") += 2;
        }
        else if (selectedClass == RANGER)
        {
            player = std::make_unique<Entity::Player>(80, 80, 50, 50, 200, "../../assets/Char_Ranger_Sprite.png");

            hotbar.getEmptySlot()->setItem(ItemFactory::createItem(Items::Bow));
            Slot *arrowSlot { hotbar.getEmptySlot() };
            arrowSlot->setItem(ItemFactory::createItem(Items::Arrow));
            arrowSlot->setAmount(25);

            player->getTraits()->at("Charisma") += 2;
        }
        else
        {
            player = std::make_unique<Entity::Player>(70, 70, 100, 100, 200, "../../assets/Char_Mage_Sprite.png");

            hotbar.getEmptySlot()->setItem(ItemFactory::createItem(Items::GreenStaff));

            player->getTraits()->at("Dexterity") += 2;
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

void entityHandler::createEnemy(const b2Vec2& position, std::vector<std::shared_ptr<Item>>& _items, std::vector<int> _amounts, ENEMY_TYPE _enemyType)
{

    int difficulty = Settings::get().difficulty;

    float hpMultiplier = 1.0f;
    float damageMultiplier = 1.0f;
    float movementSpeedMultiplier = 1.0f;

    switch (difficulty)
    {
        case 0: // Easy
            hpMultiplier = 0.75f;
            damageMultiplier = 0.75f;
            movementSpeedMultiplier = 0.9f;
            break;
        case 1: // Normal
            hpMultiplier = 1.0f;
            damageMultiplier = 1.0f;
            movementSpeedMultiplier = 1.0f;
            break;
        case 2: // Hard
            hpMultiplier = 1.5f;
            damageMultiplier = 1.25f;
            movementSpeedMultiplier = 1.1f;
            break;
        default:
            std::cerr << "Unbekannter Schwierigkeitsgrad: " << difficulty << ", nutze Standardwerte.\n";
            break;
    }

    int baseHp = 25;
    int baseDamage = 10;
    float baseAttackRange = 2.73f;
    if (_enemyType == RANGED) {
        baseAttackRange = 20.73f;
    }
    float baseMovementSpeed = 2.5f;
    int baseExperience = 10;

    int hp = static_cast<int>(baseHp * hpMultiplier);
    int dmg = static_cast<int>(baseDamage * damageMultiplier);
    float movementSpeed = baseMovementSpeed * movementSpeedMultiplier;

    if (_enemyType == MELEE)
    {
        enemies.emplace_back(std::make_unique<meleeEnemy>(
            dmg,
            baseExperience,
            hp,
            hp,
            baseAttackRange,
            movementSpeed,
            _enemyType
        ));
    }
    if (_enemyType == RANGED)
    {
        enemies.emplace_back(std::make_unique<rangedEnemy>(
            dmg,
            baseExperience,
            hp,
            hp,
            baseAttackRange,
            movementSpeed,
            _enemyType
        ));
    }

    enemies.back()->Spawn(m_WorldId, position);
    enemies.back()->setDropItems(_items, _amounts);

    // Debug-Output
    std::cout << "Gegner erstellt: HP=" << hp
            << ", Schaden=" << dmg
            << ", Bewegung=" << movementSpeed
            << ", Schwierigkeit=" << difficulty
            << std::endl;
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
    for (const auto& enemy: enemies)
    {
        enemy->render(window);
    }

    for (const auto& experience: experiences)
    {
        experience->render(window);
    }

    for (const auto& container: itemContainer)
    {
        container->render(window);
    }

    player->render(window);

    for (const auto& fadingText: fadingTexts)
    {
        fadingText->render(window);
    }

    for (auto& projectile: projectiles)
    {
        if (projectile->isSpawned())
            projectile->render(window);
    }

    for (auto& npc: npcs)
    {
        if (npc != nullptr && npc->isSpawned())
        {
            npc->render(window);
            npc->openGUI();
        }
    }
}

void entityHandler::createProjectile(b2Vec2 position, b2Rot rotation, b2Vec2 velocity)
{
    projectiles.emplace_back(
        Projectile::createAndFireFromPlayer(position, rotation, m_WorldId,
                                            "../../assets/Arrow_Sprite.png", 52, 12, 0.8f, velocity)
    );
}

void entityHandler::createMagicProjectile(const b2Vec2 position, const b2Rot rotation, const b2Vec2 velocity,
                                          const StaffWeapons *staffWeapon, const std::vector<Effects>& effects)
{
    auto projectile = Projectile::createAndFireFromPlayer(position, rotation, m_WorldId,
                                                          staffWeapon->m_projectileTexturePath, 40, 14, 0.8f, velocity,
                                                          ProjectileType::MAGIC, staffWeapon->getDamage());

    projectile->m_effects = effects; // Copy effects
    projectiles.emplace_back(std::move(projectile));
}

void entityHandler::createItemContainer(Entity::CONTAINER_TYPE _type, int _inventorySize, int _inventoryRowLength,
                                        const b2Vec2 _position)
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

void entityHandler::setPlayerPosition(b2Vec2 _position)
{
    player->setPosition(_position);
}

void entityHandler::setPlayerPosition(float x, float y)
{
    player->setPosition({ x, y });
}
