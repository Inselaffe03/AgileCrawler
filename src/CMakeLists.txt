add_executable(agilecrawler main.cpp MovingItem.cpp MovingItem.h Room.cpp Room.h)

target_link_libraries(agilecrawler PRIVATE sfml-graphics)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE box2d)
