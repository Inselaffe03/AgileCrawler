//
// Created by Justus on 10.05.2025.
//

#ifndef FH_PROJEKT_PLAYER_H
#define FH_PROJEKT_PLAYER_H

#include "SFML/Graphics.hpp"
#include "MovableEntity.h"
#include "../staticEntities/Experience/FadingText.h"
#include "../../Inventory/PlayerInventory.h"

#define PLAYER_SIZE 20

namespace Entity
{
    class Player : public MovableEntity
    {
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

    public:
        Player(int _hp, int _hpMax, int _xp);

        ~Player() = default;

        void damage(int damage);

        int getHp();

        void setHp(int _hp);

        int getHpMax();

        void setHpMax(int _hpMax);

        void addExp(int _exp);

        int getExp() const { return m_xpAmount; }

        void render(sf::RenderWindow& window) override;

        auto getTraits() const { return m_traits; }
        int getLevel() const { return m_level; }

        void increaseTraits(std::string trait, int requiredExp);

        PlayerInventory& getInventory() { return inventory; }

        int getDamage() const { return m_damage; }
        void setDamage(int _damage) { m_damage = _damage; }

        float getSpeed() const { return m_speed; }
        void setSpeed(float _speed) { m_speed = _speed; }
    };
}

#endif //FH_PROJEKT_PLAYER_H
