#include "SettingsMenu.h"

#include <imgui-SFML.h>
#include <imgui.h>
#include "SFML/Window/Event.hpp"

#include "Settings.h"
#include "../InputHandler.h"
#include "AudioManager.h"

SettingsMenu::SettingsMenu(sf::RenderWindow& window)
    : Menu(window), m_waitingForKey(-1), settings(Settings::get())
{
    m_keybinds = {
    { "Walk Forwards", &settings.moveForwardKey, 0 },
    { "Strafe Left", &settings.moveLeftKey, 1 },
    { "Walk Backwards", &settings.moveBackwardKey, 2 },
    { "Strafe Right", &settings.moveRightKey, 3 },
    { "Attack", &settings.attackKey, 4 },
    { "Open Inventory", &settings.inventoryKey, 5 },
    { "Open Player Traits", &settings.playerTraitsKey, 6 },
    {"Hotbar Hotkey 1", &settings.hotbarHotkey1, 6},
    {"Hotbar Hotkey 2", &settings.hotbarHotkey2, 7},
    {"Hotbar Hotkey 3", &settings.hotbarHotkey3, 8},
    {"Hotbar Hotkey 4", &settings.hotbarHotkey4, 9},
    {"Hotbar Hotkey 5", &settings.hotbarHotkey5, 10}
    };

    m_previousMusicPath = AudioManager::getInstance().getCurrentMusicPath();
    m_wasMusicPlaying   = AudioManager::getInstance().isMusicPlaying();
}

std::string keyToString(const sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::A: return "A";
        case sf::Keyboard::B: return "B";
        case sf::Keyboard::C: return "C";
        case sf::Keyboard::D: return "D";
        case sf::Keyboard::E: return "E";
        case sf::Keyboard::F: return "F";
        case sf::Keyboard::G: return "G";
        case sf::Keyboard::H: return "H";
        case sf::Keyboard::I: return "I";
        case sf::Keyboard::J: return "J";
        case sf::Keyboard::K: return "K";
        case sf::Keyboard::L: return "L";
        case sf::Keyboard::M: return "M";
        case sf::Keyboard::N: return "N";
        case sf::Keyboard::O: return "O";
        case sf::Keyboard::P: return "P";
        case sf::Keyboard::Q: return "Q";
        case sf::Keyboard::R: return "R";
        case sf::Keyboard::S: return "S";
        case sf::Keyboard::T: return "T";
        case sf::Keyboard::U: return "U";
        case sf::Keyboard::V: return "V";
        case sf::Keyboard::W: return "W";
        case sf::Keyboard::X: return "X";
        case sf::Keyboard::Y: return "Y";
        case sf::Keyboard::Z: return "Z";

        case sf::Keyboard::Num0: return "0";
        case sf::Keyboard::Num1: return "1";
        case sf::Keyboard::Num2: return "2";
        case sf::Keyboard::Num3: return "3";
        case sf::Keyboard::Num4: return "4";
        case sf::Keyboard::Num5: return "5";
        case sf::Keyboard::Num6: return "6";
        case sf::Keyboard::Num7: return "7";
        case sf::Keyboard::Num8: return "8";
        case sf::Keyboard::Num9: return "9";

        case sf::Keyboard::Escape: return "Escape";
        case sf::Keyboard::LControl: return "LControl";
        case sf::Keyboard::LShift: return "LShift";
        case sf::Keyboard::LAlt: return "LAlt";
        case sf::Keyboard::Space: return "Space";
        case sf::Keyboard::Enter: return "Enter";
        case sf::Keyboard::BackSpace: return "Backspace";
        case sf::Keyboard::Tab: return "Tab";
        case sf::Keyboard::Up: return "Up";
        case sf::Keyboard::Down: return "Down";
        case sf::Keyboard::Left: return "Left";
        case sf::Keyboard::Right: return "Right";

        default: return "Unknown";
    }
}

void SettingsMenu::processEvents()
{
    sf::Event evt {};
    while (m_window.pollEvent(evt))
    {
        if (evt.type == sf::Event::KeyPressed || evt.type == sf::Event::KeyReleased)
        {
            if (evt.key.code >= 0 && evt.key.code < sf::Keyboard::KeyCount)
            {
                ImGui::SFML::ProcessEvent(evt);
            }
        }
        else
        {
            ImGui::SFML::ProcessEvent(evt);
        }

        if (evt.type == sf::Event::Closed)
        {
            m_window.close();
            exit(0);
        }

        if (m_waitingForKey != -1 && evt.type == sf::Event::KeyPressed)
        {
            if (!isKeyAlreadyAssigned(evt.key.code, m_waitingForKey) && keyToString(evt.key.code) != "Unknown")
            {
                for (const auto& keybind: m_keybinds)
                {
                    if (keybind.id == m_waitingForKey)
                    {
                        *keybind.keyCode = evt.key.code;
                        m_waitingForKey = -1;
                        break;
                    }
                }
            }
        }
    }
}

bool SettingsMenu::isKeyAlreadyAssigned(const int keyCode, const int excludeId) const
{
    for (const auto& kb: m_keybinds)
    {
        if (kb.id != excludeId && *kb.keyCode == keyCode)
        {
            return true;
        }
    }
    return false;
}

void SettingsMenu::renderMenu()
{
    constexpr float c_padding = 50.0f;
    const sf::Vector2u c_winSize = m_window.getSize();

    ImGui::SetNextWindowPos(ImVec2(c_padding, c_padding), ImGuiCond_Always);
    ImGui::SetNextWindowSize(
        ImVec2(c_winSize.x - 2 * c_padding, c_winSize.y - 2 * c_padding),
        ImGuiCond_Always
    );

    ImGui::Begin("Settings", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

    const char *difficulties[] { "Easy", "Medium", "Hard" };
    ImGui::Combo("Difficulty", &settings.difficulty, difficulties, IM_ARRAYSIZE(difficulties));

    if (ImGui::CollapsingHeader("Audio", ImGuiTreeNodeFlags_DefaultOpen))
    {
        float prevVolAll     = settings.volAll;
        float prevVolMusic   = settings.volMusic;
        float prevVolEffects = settings.volEffects;

        ImGui::SliderFloat("Volume", &settings.volAll, 0.f, 100.f);
        ImGui::SliderFloat("Music", &settings.volMusic, 0.f, 100.f);
        ImGui::SliderFloat("NPC", &settings.volNPC, 0.f, 100.f);
        ImGui::SliderFloat("Effects", &settings.volEffects, 0.f, 100.f);
        ImGui::SliderFloat("Font Size", &settings.fontSize, 1.f, 5.f);

        // Change Volume instant if changed
        if (settings.volAll != prevVolAll)
            AudioManager::getInstance().setMasterVolume(settings.volAll);
        if (settings.volMusic != prevVolMusic)
            AudioManager::getInstance().setMusicVolume(settings.volMusic);
        if (settings.volEffects != prevVolEffects)
            AudioManager::getInstance().setEffectsVolume(settings.volEffects);
    }

    if (ImGui::CollapsingHeader("Keybinds", ImGuiTreeNodeFlags_DefaultOpen))
    {
        if (ImGui::BeginTable("KeybindsTable", 2))
        {
            ImGui::TableSetupColumn("Action", ImGuiTableColumnFlags_WidthFixed, 200.0f);
            ImGui::TableSetupColumn("Keybind", ImGuiTableColumnFlags_WidthFixed, 120.0f);
            ImGui::TableHeadersRow();

            auto drawKeyRow = [&](const char *label, int& keyCode, const int id)
            {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::TextUnformatted(label);

                ImGui::TableSetColumnIndex(1);
                ImGui::SetCursorPosX(ImGui::GetCursorPosX() - 10.0f);

                const std::string buttonLabel = (m_waitingForKey == id)
                                                    ? "[PRESS ANY KEY...]"
                                                    : keyToString(static_cast<sf::Keyboard::Key>(keyCode));

                if (ImGui::Button(buttonLabel.c_str(), ImVec2(100.0f, 0)))
                {
                    m_waitingForKey = id;
                }
            };

            for (const auto& keybind: m_keybinds)
            {
                drawKeyRow(keybind.label, *keybind.keyCode, keybind.id);
            }

            ImGui::EndTable();
        }
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    const float c_windowWidth = ImGui::GetWindowWidth();
    const float c_buttonWidth = (c_windowWidth - ImGui::GetStyle().ItemSpacing.x) / 2.0f;

    if (ImGui::Button("<< Save & Back", ImVec2(c_buttonWidth, 40)))
    {
        AudioManager::getInstance().setMusicVolume(settings.volMusic);
        AudioManager::getInstance().setEffectsVolume(settings.volEffects);
        AudioManager::getInstance().setMasterVolume(settings.volAll);

        settings.save();
        settings.bindKeys();

        ImGuiIO& io{ImGui::GetIO()};
        io.FontGlobalScale = settings.fontSize;

        // Musik ggf. wiederherstellen
        if (m_wasMusicPlaying && !m_previousMusicPath.empty())
        {
            AudioManager::getInstance().playMusic(m_previousMusicPath, true);
        }

        m_choice = 0;
        m_shouldExit = true;
    }

    ImGui::SameLine();
    if (ImGui::Button("Reset Keybinds", ImVec2(c_buttonWidth, 40)))
    {
        settings.loadDefaultKeys();
        settings.save();
    }

    ImGui::End();
}
