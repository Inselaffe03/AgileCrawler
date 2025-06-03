set( ENTITY_SOURCE
        entities/movableEntities/MovableEntity.h
        entities/movableEntities/MovableEntity.cpp
        entities/movableEntities/Player.h
        entities/movableEntities/Player.cpp
        entities/movableEntities/Enemies/Enemy.cpp
        entities/movableEntities/Enemies/meleeEnemy.cpp
        entities/staticEntities/StaticEntity.cpp
        entities/staticEntities/Experience.cpp
)

set ( STARTMENU_SOURCE
        startmenu.cpp
        startmenu.h
        Settings/SettingsMenu.cpp
        Settings/SettingsMenu.h
        Settings/Settings.cpp
        Settings/Settings.h
        InputHandler.cpp
        InputHandler.h
)

set ( ROOM_SOURCE
        Room.h
        Room.cpp
)

set( INVENTORY_SOURCE
        Inventory/Slot.cpp
        Inventory/Slot.h
        Inventory/Inventory.cpp
        Inventory/Inventory.h
        Inventory/PlayerInventory.cpp
        Inventory/PlayerInventory.h
        Inventory/InventoryManager.cpp
        Inventory/InventoryManager.h
)

set ( ITEM_SOURCE
        Items/Item.cpp
        Items/Item.h
        Items/ExampleItem.cpp
        Items/ExampleItem.h
        entities/movableEntities/Projectile/Projectile.cpp
        entities/movableEntities/Projectile/Projectile.h
        Items/Effects.cpp
        Items/Effects.h
        Items/Potions.cpp
        Items/Potions.h
        Items/Weapons.cpp
        Items/Weapons.h
        Items/RangedWeapons.cpp
        Items/RangedWeapons.h
        Items/MeleeWeapon.cpp
        Items/MeleeWeapon.h
)

add_executable(agilecrawler main.cpp
        Constants.h
        ${STARTMENU_SOURCE}
        ${ENTITY_SOURCE}
        ${ROOM_SOURCE}
        ${INVENTORY_SOURCE}
        ${ITEM_SOURCE}
)

target_link_libraries(agilecrawler PRIVATE sfml-graphics)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE box2d)
