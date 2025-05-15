set( ENTITY_SOURCE
        entities/movableEntities/MovableEntity.h
        entities/movableEntities/MovableEntity.cpp
        entities/movableEntities/Player.h
        entities/movableEntities/Player.cpp
        Constants.h
)

add_executable(agilecrawler main.cpp
        ${ENTITY_SOURCE}
)

target_link_libraries(agilecrawler PRIVATE sfml-graphics)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE box2d)
