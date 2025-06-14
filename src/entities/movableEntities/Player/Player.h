//
// Created by Justus on 10.05.2025.
//

#ifndef FH_PROJEKT_PLAYER_H
#define FH_PROJEKT_PLAYER_H

#include "SFML/Graphics.hpp"
#include "../MovableEntity.h"
#include "../../staticEntities/Experience/FadingText.h"
#include "../../../Inventory/PlayerInventory.h"
#include "imgui-SFML.h"
#include "../../../Items/Item.h"
#include "../../../Menus/PlayerClassMenu.h"
#include "Enemies/Weapon.h"

#define PLAYER_SIZE 20

namespace Entity
{
    class Player : public MovableEntity
    {
        PlayerClass m_selectedClass;
        std::unique_ptr<MovableEntity> m_equipedItem;
        b2JointId m_itemJoint;
        int m_level { 0 };
        int hp;
        int hpMax;
        int m_xpAmount;
        int m_damage { 10 };
        float m_speed { 5 };
        float m_maxSpeed { 20.0f };
        sf::Texture heartTexture;
        sf::Font font;

        std::map<std::string, int> m_traits {
        { "Strength", 0 }, { "Dexterity", 0 }, { "Vigor", 0 }, { "Charisma", 0 }
        };
        PlayerInventory inventory;

        void renderText(sf::RenderWindow &window, int leftPos, int topPos, std::string text);
        int m_frameCounter { 0 };

    public:
        Player(int _hp, int _hpMax, int _xp, const std::string& texturePath);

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

        auto getTraits() { return &m_traits; }
        int getLevel() const { return m_level; }
        void doAttack(Player *player, const b2WorldId& worldId);

        void increaseTraits(std::string trait, int requiredExp);

        PlayerInventory& getInventory() { return inventory; }

        void renderTraits(sf::RenderWindow& window, int posX, int posY);

        int getDamage() const { return m_damage; }
        void setDamage(int _damage) { m_damage = _damage; }

        float getSpeed() const { return m_speed; }
        void setSpeed(float _speed) { m_speed = _speed; }
    private:
        void equipWeapon(b2WorldId worldId);
        int m_frameCounter { 0 };
        std::unique_ptr<Entity::Weapon> m_weapon;
        b2JointId m_weaponJoint;


        /// virtual method for a common function, to be implemented by derived classes
        /// @param worldId
        virtual void doAttack(const b2WorldId& worldId) = 0;
    };
}

#endif //FH_PROJEKT_PLAYER_H
