//
// Created by Oskar Neuhuber on 27.01.23.
//

#include "SoundManager.h"
#include <cassert>

#include <utility>
sf::SoundBuffer &SoundManager::getSoundBuffer(const std::string& file)
{
    if (!soundBuffers.contains(file)) {
        loadSoundBuffer(file);
    }
    return soundBuffers.at(file);
}

void SoundManager::loadSoundBuffer(const std::string& file) {
    soundBuffers.insert(std::make_pair(file, sf::SoundBuffer()));
    auto &soundBuffer = soundBuffers.at(file);
    auto loaded = soundBuffer.loadFromFile(resourcesPath + "/" + file);
    assert(loaded && soundBuffer.getSampleCount() > 0);
}
SoundManager::SoundManager(std::string resourcesPath) : resourcesPath(std::move(resourcesPath)) {}
