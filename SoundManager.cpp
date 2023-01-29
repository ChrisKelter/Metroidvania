//
// Created by Oskar Neuhuber on 27.01.23.
//

#include "SoundManager.h"

#include <utility>
sf::SoundBuffer &SoundManager::getSoundBuffer(std::string file)
{
    if (soundBuffers.find(file) == soundBuffers.end()) {
        loadSoundBuffer(file);
    }
    return soundBuffers.at(file);
}

void SoundManager::loadSoundBuffer(std::string file) {
    soundBuffers.insert(std::make_pair(file, sf::SoundBuffer()));
    auto soundBuffer = soundBuffers.at(file);
    soundBuffer.loadFromFile(resourcesPath + "/" + file);
    assert(soundBuffer.getSampleCount() > 0);
}
SoundManager::SoundManager(std::string resourcesPath) : resourcesPath(std::move(resourcesPath)) {}
