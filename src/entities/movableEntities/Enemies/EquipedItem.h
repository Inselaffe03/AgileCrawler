//
// Created by pat on 5/27/25.
//

#ifndef WEAPON_H
#define WEAPON_H
#include <memory>

#include "../MovableEntity.h"

class Item;

namespace Entity
{
    class EquipedItem : public MovableEntity
    {
    public:
        ///
        /// @param item
        EquipedItem(std::shared_ptr<Item> item);

        EquipedItem(std::shared_ptr<Item> item, float scale);

        void useItem();

        void update(b2Rot playerBodyRotation, b2Vec2 playerPosition);

        b2RevoluteJointDef m_jointToOwner;
        std::shared_ptr<Item> m_Item;

    };
}


#endif //WEAPON_H
