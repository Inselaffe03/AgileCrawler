//
// Created by Justus on 10.05.2025.
//

#ifndef FH_PROJEKT_PLAYER_H
#define FH_PROJEKT_PLAYER_H

#include "SFML/Graphics.hpp"
#include "MovableEntity.h"

#define PLAYER_SIZE 20


class Player : public MovableEntity {
    int hp;
    int hpMax;
public:
    Player();

    int getHp();

    void setHp(int hp);

    int getMaxHp();

    void setMaxHp(int maxHp);
};


#endif //FH_PROJEKT_PLAYER_H
