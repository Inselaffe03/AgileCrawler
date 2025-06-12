#include "AudioManager.h"
#include <iostream>
#include <algorithm>

AudioManager::AudioManager()
{
}

AudioManager& AudioManager::getInstance()
{
    static AudioManager instance;
    return instance;
}

void AudioManager::init()
{
    loadSound("player_hit",   "../../assets/sounds/effects/player_hit.ogg");
    loadSound("player_death", "../../assets/sounds/effects/player_death.ogg");
    loadSound("enemy_hit",    "../../assets/sounds/effects/enemy_hit.ogg");
    loadSound("enemy_death",  "../../assets/sounds/effects/enemy_death.ogg");
    loadSound("level_up", "../../assets/sounds/effects/level_up.ogg");
    loadSound("npc_greeting", "../../assets/sounds/effects/npc_greeting.ogg");
    loadSound("npc_trade", "../../assets/sounds/effects/npc_trade.ogg");
    loadSound("chest_open", "../../assets/sounds/effects/chest_open.ogg");
    loadSound("chest_close", "../../assets/sounds/effects/chest_close.ogg");
    loadSound("weapon_swing", "../../assets/sounds/effects/weapon_swing.ogg");
    loadSound("projectile_fire", "../../assets/sounds/effects/projectile_fire.ogg");
    loadSound("menu", "../../assets/sounds/msuic/startmenu_music.ogg");
    loadSound("game", "../../assets/sounds/music/background_music.ogg");
}

bool AudioManager::loadSound(const std::string& key, const std::string& filepath)
{
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile(filepath))
    {
        std::cerr << "Failed to load sound: " << filepath << std::endl;
        return false;
    }

    // SoundBuffer muss im Map bleiben, sonst wird er zerstört
    m_soundBuffers[key] = buffer;

    // sf::Sound kann nicht kopiert werden, also erzeugen wir Sound mit Referenz auf Buffer
    sf::Sound sound;
    sound.setBuffer(m_soundBuffers[key]);
    sound.setVolume(m_effectsVolume);

    m_sounds[key] = sound;

    return true;
}

void AudioManager::playSound(const std::string& soundKey)
{
    auto it = m_sounds.find(soundKey);
    if (it != m_sounds.end())
    {
        it->second.play();
    }
    else
    {
        std::cerr << "Sound not found: " << soundKey << std::endl;
    }
}

void AudioManager::playSound(const std::string& soundKey, float customVolume)
{
    auto it = m_sounds.find(soundKey);
    if (it != m_sounds.end())
    {
        float clampedVolume = std::max(0.f, std::min(customVolume, 100.f));
        it->second.setVolume((clampedVolume / 100.f) * m_masterVolume);
        it->second.play();
    }
    else
    {
        std::cerr << "Sound not found: " << soundKey << std::endl;
    }
}

void AudioManager::playMusic(const std::string& musicKey, bool loop)
{
    // Für Einfachheit: wir verwenden hier nur einen Musik-Stream, der aktuell geöffnete
    if (!m_music.openFromFile(musicKey))
    {
        std::cerr << "Failed to load music: " << musicKey << std::endl;
        return;
    }
    m_music.setLoop(loop);
    m_music.setVolume(m_musicVolume);
    m_music.play();
}

void AudioManager::stopMusic()
{
    m_music.stop();
}

void AudioManager::setMasterVolume(float volume)
{
    m_masterVolume = volume;

    // Berechne resultierende Lautstärken auf Basis der Einzelwerte
    m_music.setVolume((m_musicVolume / 100.f) * m_masterVolume);

    for (auto& [key, sound] : m_sounds)
    {
        sound.setVolume((m_effectsVolume / 100.f) * m_masterVolume);
    }
}

void AudioManager::setMusicVolume(float volume)
{
    m_musicVolume = volume;
    m_music.setVolume((m_musicVolume / 100.f) * m_masterVolume);
}

void AudioManager::setEffectsVolume(float volume)
{
    m_effectsVolume = volume;
    for (auto& [key, sound] : m_sounds)
    {
        sound.setVolume((m_effectsVolume / 100.f) * m_masterVolume);
    }
}