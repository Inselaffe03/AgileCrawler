cmake_minimum_required(VERSION 3.26)
project(fh_projekt)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.1
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)

set(IMGUI_SOURCES
        imgui/imconfig.h
        imgui/imgui.cpp
        imgui/imgui.h
        imgui/imgui_demo.cpp
        imgui/imgui_draw.cpp
        imgui/imgui_internal.h
        imgui/imgui_tables.cpp
        imgui/imgui_widgets.cpp
        imgui/imstb_rectpack.h
        imgui/imstb_textedit.h
        imgui/imstb_truetype.h
)

add_executable(hello_world hello_world/main.cpp)
target_link_libraries(hello_world PRIVATE SFML::Graphics)

add_executable(agilecrawler src/main.cpp
        src/Player.cpp
        src/Player.h
        ${IMGUI_SOURCES}
)
target_link_libraries(agilecrawler PRIVATE SFML::Graphics)

