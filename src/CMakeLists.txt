set( ENTITY_SOURCE
        entities/movableEntities/MovableEntity.h
        entities/movableEntities/MovableEntity.cpp
        entities/movableEntities/Player.h
        entities/movableEntities/Player.cpp
        Constants.h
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

add_executable(agilecrawler main.cpp
        ${STARTMENU_SOURCE}
        ${ENTITY_SOURCE}
)

target_link_libraries(agilecrawler PRIVATE sfml-graphics)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE box2d)
