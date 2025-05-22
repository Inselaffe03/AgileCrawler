set( ENTITY_SOURCE
        entities/movableEntities/MovableEntity.h
        entities/movableEntities/MovableEntity.cpp
        entities/movableEntities/Player.h
        entities/movableEntities/Player.cpp
        entities/movableEntities/Enemies/Enemy.cpp
        entities/movableEntities/Enemies/meleeEnemy.cpp
        Constants.h
        entities/staticEntities/StaticEntity.cpp
        entities/staticEntities/Experience.cpp
        Inventory/Inventory.cpp
        Inventory/Inventory.h
        Inventory/PlayerInventory.cpp
        Inventory/PlayerInventory.h
        Inventory/Slot.cpp
        Inventory/Slot.h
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

add_executable(agilecrawler main.cpp
        ${STARTMENU_SOURCE}
        ${ENTITY_SOURCE}
        ${ROOM_SOURCE}
)

target_link_libraries(agilecrawler PRIVATE sfml-graphics)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE box2d)
