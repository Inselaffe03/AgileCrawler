#ifndef SETTINGS_H
#define SETTINGS_H

#include <string>

class Settings {
public:
    static Settings& get();

    float volAll{};
    float volMusic{};
    float volNPC{};
    float volEffects{};
    int difficulty{}; // 0 = easy, 1 = medium, 2 = hard
    int moveForwardKey{};
    int moveLeftKey{};
    int moveBackwardKey{};
    int moveRightKey{};
    int jumpKey{};
    int inventoryKey{};

    void loadDefaults();
    void loadDefaultKeys();
    void save() const;

private:
    Settings();

    void load();

    const std::string c_filePath = "settings.cfg";
};

#endif
