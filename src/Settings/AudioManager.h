#pragma once

#include <SFML/Audio.hpp>
#include <map>
#include <string>

class AudioManager
{
public:
    static AudioManager& getInstance();

    // Initialisiert AudioManager, lädt Sounds
    void init();

    // Spielt einen Soundeffekt
    void playSound(const std::string& soundKey);
    void playSound(const std::string& soundKey, float customVolume);

    // Spielt Hintergrundmusik (optional)
    void playMusic(const std::string& musicKey, bool loop = true);
    void stopMusic();

    // Lautstärke regeln
    void setMasterVolume(float volume);
    void setMusicVolume(float volume);     // 0 - 100
    void setEffectsVolume(float volume);   // 0 - 100

    std::string getCurrentMusicPath() const;
    bool isMusicPlaying() const;

private:
    AudioManager();
    ~AudioManager() = default;
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    // Lädt einzelne Sounddatei
    bool loadSound(const std::string& key, const std::string& filepath);

    std::map<std::string, sf::SoundBuffer> m_soundBuffers;
    std::map<std::string, sf::Sound> m_sounds;

    sf::Music m_music;
    std::string m_currentMusicPath;

    float m_masterVolume = 100.f;
    float m_musicVolume = 50.f;
    float m_effectsVolume = 50.f;
};