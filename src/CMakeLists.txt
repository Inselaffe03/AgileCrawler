add_executable(agilecrawler main.cpp)

target_link_libraries(agilecrawler PRIVATE sfml-graphics)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE bodx2d)
