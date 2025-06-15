#ifndef SETTINGS_H
#define SETTINGS_H

#include <string>

/**
 * @class Settings
 * @brief Stores and manages game settings.
 *
 * The Settings class is implemented as a singleton and provides an interface to manage 
 * game settings.
 * It supports loading defaults, saving custom settings, and loading settings from a configuration file.
 */
class Settings {
public:
    /**
     * @brief Returns the singleton instance of Settings.
     *
     * @return Reference to the single global Settings instance.
     */
    static Settings& get();

    float volAll{};
    float volMusic{};
    float volNPC{};
    float volEffects{};
    float fontSize{};
    int difficulty{}; // 0 = easy, 1 = medium, 2 = hard
    int moveForwardKey{};
    int moveLeftKey{};
    int moveBackwardKey{};
    int moveRightKey{};
    int attackKey{};
    int inventoryKey{};
    int playerTraitsKey{};
    int hotbarHotkey1{};
    int hotbarHotkey2{};
    int hotbarHotkey3{};
    int hotbarHotkey4{};
    int hotbarHotkey5{};

    /**
     * @brief Loads all default settings, including volumes, difficulty, and default key bindings.
     */
    void loadDefaults();

    /**
     * @brief Restores default values for all key bindings.
     */
    void loadDefaultKeys();

    /**
     * @brief Saves the current settings to a configuration file.
     *
     * Writes all current property values to the configuration file.
     */
    void save() const;

    /**
     * @brief Binds all keys for the Inputhandler
     */
    void bindKeys() const;

private:
    /**
     * @brief Constructs a new Settings object.
     *
     * Initializes settings by loading defaults and reading from file.
     */
    Settings();

    /**
     * @brief Loads settings values from the configuration file.
     *
     * Reads values from the configuration file and overwrites internal variables.
     */
    void load();

    const std::string c_filePath = "settings.cfg"; ///< Path to the configuration file.
};

#endif
