add_executable(agilecrawler main.cpp MovingItem.cpp MovingItem.h
        Inventory/Inventory.cpp
        Inventory/Inventory.h
        Inventory/PlayerInventory.cpp
        Inventory/PlayerInventory.h
        Inventory/Slot.cpp
        Inventory/Slot.h)

target_link_libraries(agilecrawler PRIVATE sfml-graphics)
target_link_libraries(agilecrawler PRIVATE ImGui-SFML::ImGui-SFML)
target_link_libraries(agilecrawler PRIVATE box2d)
