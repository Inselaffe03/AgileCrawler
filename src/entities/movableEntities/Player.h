//
// Created by Justus on 10.05.2025.
//

#ifndef FH_PROJEKT_PLAYER_H
#define FH_PROJEKT_PLAYER_H

#include "SFML/Graphics.hpp"
#include "MovableEntity.h"
#include "../staticEntities/Experience/FadingText.h"
#include "../../Inventory/PlayerInventory.h"
#include "Enemies/Weapon.h"

#define PLAYER_SIZE 20

namespace Entity
{
    class Player : public MovableEntity
    {
        std::unique_ptr<MovableEntity> m_equipedItem;
        b2JointId m_itemJoint;
        int m_level { 0 };
        int hp;
        int hpMax;
        int m_xpAmount;
        sf::Texture heartTexture;
        sf::Font font;

        std::map<std::string, int> m_traits {
        { "Strength", 0 }, { "Dexterity", 0 }, { "Vigor", 0 }, { "Charisma", 0 }
        };
        PlayerInventory inventory;

    public:
        Player(int _hp, int _hpMax, int _xp);

        ~Player() = default;

        void damage(int damage);

        void equipItem(b2WorldId worldId, const std::shared_ptr<Item>& item);

        int getHp();

        void setHp(int _hp);

        int getHpMax();

        void setHpMax(int _hpMax);

        void addExp(int _exp);

        int getExp() const { return m_xpAmount; }

        void render(sf::RenderWindow& window) override;

        auto getTraits() const { return m_traits; }
        int getLevel() const { return m_level; }
        void doAttack(Player *player, const b2WorldId& worldId);
        void increaseTraits(std::string trait);

        PlayerInventory& getInventory() { return inventory; }
    private:
        void equipWeapon(b2WorldId worldId);
        int m_frameCounter { 0 };
        std::unique_ptr<Entity::Weapon> m_weapon;
        b2JointId m_weaponJoint;

    };
}

#endif //FH_PROJEKT_PLAYER_H
