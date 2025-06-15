#include "AudioManager.h"
#include <iostream>
#include <algorithm>
#include "Settings.h"

AudioManager::AudioManager()
: m_masterVolume ( Settings::get().volAll      )
, m_musicVolume  ( Settings::get().volMusic    )
, m_effectsVolume( Settings::get().volEffects  )
{
    std::cout << "[AudioManager ctor] Volumes from Settings: "
              << "Master=" << m_masterVolume
              << " Music="  << m_musicVolume
              << " FX="     << m_effectsVolume
              << std::endl;
}

AudioManager& AudioManager::getInstance()
{
    static AudioManager instance;
    return instance;
}

void AudioManager::init()
{

    m_masterVolume = Settings::get().volAll;
    m_musicVolume = Settings::get().volMusic;
    m_effectsVolume = Settings::get().volEffects;

    setMasterVolume(m_masterVolume);
    setMusicVolume(m_musicVolume);
    setEffectsVolume(m_effectsVolume);

    loadSound("player_hit",   "../../assets/sounds/effects/player_hit.ogg");
    loadSound("player_death", "../../assets/sounds/effects/player_death.ogg");
    loadSound("enemy_hit",    "../../assets/sounds/effects/enemy_hit.ogg");
    loadSound("enemy_death",  "../../assets/sounds/effects/enemy_death.ogg");
    loadSound("item_npc_greeting", "../../assets/sounds/effects/item_npc_greeting.ogg");
    loadSound("item_npc_trade", "../../assets/sounds/effects/item_npc_trade.ogg");
    loadSound("experience_npc_trade", "../../assets/sounds/effects/experience_npc_trade.ogg");
    loadSound("experience_npc_greeting", "../../assets/sounds/effects/experience_npc_greeting.ogg");
    loadSound("chest_open", "../../assets/sounds/effects/chest_open.ogg");
    loadSound("chest_close", "../../assets/sounds/effects/chest_close.ogg");
    loadSound("projectile_fire", "../../assets/sounds/effects/projectile_fire.ogg");
}

bool AudioManager::loadSound(const std::string& key, const std::string& filepath)
{
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile(filepath))
    {
        std::cerr << "Failed to load sound: " << filepath << std::endl;
        return false;
    }

    m_soundBuffers[key] = buffer;

    sf::Sound sound;
    sound.setBuffer(m_soundBuffers[key]);
    sound.setVolume(m_effectsVolume);
    sound.setLoop(false);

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

void AudioManager::playMusic(const std::string& musicPath, bool loop)
{
    if (m_currentMusicPath == musicPath && m_music.getStatus() == sf::SoundSource::Playing)
    {
        // Musik läuft bereits – ignoriere
        return;
    }

    if (!m_music.openFromFile(musicPath))
    {
        std::cerr << "Failed to load music: " << musicPath << std::endl;
        return;
    }

    m_music.setLoop(loop);
    m_music.setVolume((m_musicVolume / 100.f) * m_masterVolume);
    m_music.play();

    m_currentMusicPath = musicPath;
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

std::string AudioManager::getCurrentMusicPath() const
{
    return m_currentMusicPath;
}

bool AudioManager::isMusicPlaying() const
{
    return m_music.getStatus() == sf::Music::Playing;
}