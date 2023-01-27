//
// Created by one on 25.01.2023.
//

#include "SoundSystem.h"
void SoundSystem::update()
{
    for (const auto entity : entities) {
        auto &sounds = getComponent<SoundComponent>(entity).sounds;
        const auto &actions = getComponent<ActionState>(entity).getActions();

        for (const auto action : actions) {
            if (sounds.find(action) == sounds.end())
                continue; // no sound for this action

            auto &[ path,sound] = sounds.at(action);

            std::cout << "sounds: " << &sounds << std::endl;
            std::cout << "at" << &sounds.at(action) << std::endl;

            std::cout << "pair: " << " sound: " << &sound <<" buffer: " << sound.getBuffer() << std::endl;

            std::cout << "offset ms " << sound.getPlayingOffset().asMilliseconds() << std::endl;

            if (sound.getBuffer() == nullptr){
                auto &buffer = soundManager.getSoundBuffer(path);
                sound.setBuffer(buffer);
                std::cout << "pair: " << " sound: " << &sound <<" buffer: " << sound.getBuffer() << std::endl << std::endl;

                sound.setLoop(true);
                std::cout << "initialize sound" << std::endl;
            }

            if (sound.getStatus() != sf::Sound::Status::Playing) {
                std::cout << "play sound" << std::endl;
                sound.play();
            }
        }

        // stop sounds that are not in the action state anymore
        for (auto &[action, pair] : sounds) {
            if (actions.find(action) == actions.end()) {
                auto& sound = std::get<sf::Sound>(sounds.at(action));
                if (sound.getStatus() == sf::Sound::Status::Playing)
                    std::cout << " stop sound" << std::endl;
                sound.stop();
            }
        }
    }
}
