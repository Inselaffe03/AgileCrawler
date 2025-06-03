//
// Created by Justus on 10.05.2025.
//

#ifndef FH_PROJEKT_PLAYER_H
#define FH_PROJEKT_PLAYER_H

#include "SFML/Graphics.hpp"
#include "MovableEntity.h"

#define PLAYER_SIZE 20

namespace Entity
{
    class Player : public MovableEntity
    {
        int m_level { 0 };
        int hp;
        int hpMax;
        int m_xpAmount;
        std::map<std::string, int> m_traits {
        { "Strength", 0 }, { "Dexterity", 0 }, { "Vigor", 0 }, { "Charisma", 0 }
        };

    public:
        Player(int _hp, int _hpMax, int _xp);

        ~Player() = default;

        int getHp();

        void setHp(int _hp);

        int getHpMax();

        void setHpMax(int _hpMax);

        void addExp(int _exp);

        int getExp() const { return m_xpAmount; }

        auto getTraits() const { return m_traits; }
        int getLevel() const { return m_level; }

        void increaseTraits(std::string trait);
    };
}

#endif //FH_PROJEKT_PLAYER_H
