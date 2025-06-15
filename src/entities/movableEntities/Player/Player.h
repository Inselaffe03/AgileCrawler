//
// Created by Justus on 10.05.2025.
//

#ifndef FH_PROJEKT_PLAYER_H
#define FH_PROJEKT_PLAYER_H

#include "imgui-SFML.h"
#include "../MovableEntity.h"
#include "../MovableEntity.h"
#include "../../../Inventory/PlayerInventory.h"
#include "../../../Inventory/PlayerInventory.h"
#include "../../../Items/Item.h"
#include "../../../Menus/PlayerClassMenu.h"
#include "../../staticEntities/Experience/FadingText.h"
#include "../../staticEntities/Experience/FadingText.h"
#include "../Enemies/EquipedItem.h"
#include "SFML/Graphics.hpp"

#define PLAYER_SIZE 20

namespace Entity
{
    class Player : public MovableEntity
    {
        std::unique_ptr<EquipedItem> m_equipedItem;
        b2JointId m_itemJoint;
        PlayerClass m_selectedClass;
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

        void renderText(sf::RenderWindow &window, int leftPos, int topPos, std::string text);
        int m_frameCounter { 0 };

    public:
        std::vector<Effects> m_currentEffects;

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

        void update() override;

        auto getTraits() { return &m_traits; }
        int getLevel() const { return m_level; }
        void doAttack(Player *player, const b2WorldId& worldId);
        void increaseTraits(std::string trait);

        void updateEffects();

        bool hasEffect(effectType effectType) const;

        PlayerInventory& getInventory() { return inventory; }

        void renderTraits(sf::RenderWindow& window, int posX, int posY);

        /// virtual method for a common function, to be implemented by derived classes
        /// @param worldId
        virtual void doAttack(const b2WorldId& worldId) = 0;
    private:
        std::unique_ptr<Entity::EquipedItem> m_weapon;
        b2JointId m_weaponJoint;
        int m_effectFrameCounter { 0 };

        void equipWeapon(b2WorldId worldId);

        void renderEffects(sf::RenderWindow& window) const;

    };
}

#endif //FH_PROJEKT_PLAYER_H
