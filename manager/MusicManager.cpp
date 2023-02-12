//
// Created by Oskar Neuhuber on 11.02.23.
//

#include "MusicManager.h"
#include <iostream>

void MusicManager::startMusic(const std::string &name)
{
    if (!musics.contains(name)) {
        musics.insert(std::make_pair(name, std::make_unique<sf::Music>()));
        bool opened = musics.at(name)->openFromFile(resourcesPath + "/" + name + ".ogg");
        if(!opened) {
         std::cerr << "Could not open music name " << name << std::endl;
         return ;
        }
    }
    auto &music = musics.at(name);

    if (music->getStatus() == sf::Sound::Status::Playing) {
        return;
    }

    for (const auto &[_, m] : musics) {
        m->stop();
    }
    music->play();
}
