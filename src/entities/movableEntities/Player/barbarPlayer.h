//
// Created by patrik on 6/13/25.
//

#ifndef BARBARPLAYER_H
#define BARBARPLAYER_H
#include "Player.h"
#include "../Enemies/EquipedItem.h"
namespace Entity
{
    class barbarPlayer : public Player
    {
    public:
        using Player::Player;

        ///
        ///sleeps the weapon, in older versions this helped to
        /// stop sliding the player around with the weapon while standing still
        void sleepWeapon() const;

        ///@brief player equips a sword.
        /// @param worldId
        void doAttack(const b2WorldId& worldId) override;

        ///
        /// despawns and resets the unique_ptr
        void dequipWeapon();

        /// renders the player and the weapon if it exists
        /// @param window
        void render(sf::RenderWindow& window);

        ///
        /// updates the player and the weapon if it exists
        void update();

        /*getter and setter*/
        EquipedItem *getWeapon() const { return m_weapon ? m_weapon.get() : nullptr; }

        bool dequipWeaponNextCycle() const { return m_dequipWeapon; }

    private:
        std::unique_ptr<Entity::EquipedItem> m_weapon;
        bool m_dequipWeapon { false };

        /// equips a weapon to the player
        /// @param worldId
        void equipWeapon(b2WorldId worldId);
    };
}


#endif //BARBARPLAYER_H
