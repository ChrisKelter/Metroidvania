//
// Created by Oskar Neuhuber on 27.01.23.
//

#pragma once

#include "SFML/Audio.hpp"
#include <unordered_map>

class SoundManager {
  private:
    std::string resourcesPath;
    std::unordered_map<std::string, sf::SoundBuffer> soundBuffers;
    void loadSoundBuffer(const std::string& file);
public:
  explicit SoundManager(std::string resourcesPath);
  sf::SoundBuffer &getSoundBuffer(const std::string& file);
};
