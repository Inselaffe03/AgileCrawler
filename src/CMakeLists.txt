set(ENTITY_SOURCE
        entities/movableEntities/MovableEntity.cpp
        entities/movableEntities/Player.cpp
        entities/movableEntities/Enemies/Enemy.cpp
        entities/movableEntities/Enemies/meleeEnemy.cpp
        Constants.h
)
add_executable(agilecrawler main.cpp
        ${ENTITY_SOURCE}
)

target_link_libraries(agilecrawler PRIVATE sfml-graphics)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE box2d)
