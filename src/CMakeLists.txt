add_executable(agilecrawler main.cpp MovingItem.cpp MovingItem.h InputHandler.cpp InputHandler.h)

target_link_libraries(agilecrawler PRIVATE sfml-graphics)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE box2d)
