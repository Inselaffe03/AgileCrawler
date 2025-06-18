set( ENTITY_SOURCE
        entities/movableEntities/MovableEntity.h
        entities/movableEntities/MovableEntity.cpp
        entities/movableEntities/Player/Player.h
        entities/movableEntities/Player/Player.cpp
        entities/movableEntities/Enemies/Enemy.cpp
        entities/movableEntities/Enemies/meleeEnemy.cpp
        entities/staticEntities/StaticEntity.cpp
        entities/staticEntities/Experience/Experience.cpp
        entities/staticEntities/Experience/Experience.h
        entities/staticEntities/NPC/neutralNPC.h
        entities/staticEntities/NPC/neutralNPC.cpp
        entities/staticEntities/NPC/experienceNPC.h
        entities/staticEntities/NPC/experienceNPC.cpp
        entities/staticEntities/NPC/itemNPC.h
        entities/staticEntities/NPC/itemNPC.cpp
        entities/movableEntities/Projectile/Projectile.cpp
        entities/movableEntities/Projectile/Projectile.h
        entities/staticEntities/Experience/FadingText.h
        entities/staticEntities/Experience/FadingText.cpp
        entities/movableEntities/Enemies/EquipedItem.h
        entities/movableEntities/Enemies/EquipedItem.cpp
        entities/staticEntities/ItemContainer.cpp
        entities/staticEntities/ItemContainer.h
        entities/movableEntities/Enemies/AStarPathfinder.cpp
        entities/movableEntities/Enemies/AStarPathfinder.h
        entities/movableEntities/Enemies/rayCasting.cpp
        entities/movableEntities/Enemies/rayCasting.h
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
        levelGenerator.h
        levelGenerator.cpp
        Level.h
        Level.cpp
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
        Inventory/Hotbar.cpp
        Inventory/Hotbar.h
)

set ( ITEM_SOURCE
        Items/Item.cpp
        Items/Item.h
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
        Items/ItemFactory.cpp
        Items/ItemFactory.h
        Items/StaffWeapons.cpp
        Items/StaffWeapons.h
)

set(Utilities_SOURCE
        entityHandler.h
        entityHandler.cpp
        collisionHandler.cpp
        collisionHandler.h
        Menus/Menu.cpp
        Menus/Menu.h
        Menus/DeathMenu.cpp
        Menus/DeathMenu.h
        Menus/PauseMenu.cpp
        collisionHandler.h
        Menus/PauseMenu.h
        Menus/PlayerClassMenu.cpp
        Menus/PlayerClassMenu.h
        Settings/AudioManager.cpp
        Settings/AudioManager.h
        entities/movableEntities/Enemies/rangedEnemy.cpp
        entities/movableEntities/Enemies/rangedEnemy.h
        templates/templateFunktions.h
)

set(OPENAL_DLL "${CMAKE_BINARY_DIR}/_deps/sfml-src/extlibs/bin/x64/OpenAL32.dll")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/src")

add_executable(agilecrawler main.cpp
        Constants.h
        ${STARTMENU_SOURCE}
        ${ENTITY_SOURCE}
        ${ROOM_SOURCE}
        ${INVENTORY_SOURCE}
        ${ITEM_SOURCE}
        ${Utilities_SOURCE}
)

target_link_libraries(agilecrawler PRIVATE sfml-graphics sfml-audio)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE box2d)

if(WIN32)
add_custom_command(TARGET agilecrawler POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${OPENAL_DLL}"
        $<TARGET_FILE_DIR:agilecrawler>
        COMMENT "Copying OpenAL32.dll to runtime dir"
)
endif ()