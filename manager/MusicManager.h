//
// Created by Oskar Neuhuber on 11.02.23.
//

#pragma once

#include <SFML/Audio.hpp>
#include <unordered_map>

class MusicManager {
    private:
        std::string resourcesPath;
        std::unordered_map<std::string, std::unique_ptr<sf::Music>> musics;
    public:
        explicit MusicManager(std::string resourcesPath) : resourcesPath(std::move(resourcesPath)) {};
        void startMusic(const std::string&name);
};
