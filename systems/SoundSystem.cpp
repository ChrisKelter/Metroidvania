//
// Created by one on 25.01.2023.
//

#include "SoundSystem.h"
void SoundSystem::update()
{
    for (const auto entity : entities) {
        SoundComponent &soundComponent = getComponent<SoundComponent>(entity);
        auto &sounds = soundComponent.sounds;
        auto &paths = soundComponent.paths;
        const auto &actions = getComponent<ActionState>(entity).getActions();

        for (const auto action : actions) {
            if (sounds.find(action) == sounds.end())
                continue; // no sound for this action

            auto &sound = sounds.at(action);
            auto &path = paths.at(action);

            std::cout << "offset ms " << sound.getPlayingOffset().asMilliseconds() << std::endl;

            if (sound.getBuffer() == nullptr){
                auto &buffer = soundManager.getSoundBuffer(path);
                sound.setBuffer(buffer);
                std::cout << "initialized sound " << &sound << " with buffer " << &buffer << std::endl;
            }

            if (sound.getStatus() != sf::Sound::Status::Playing) {
                std::cout << "play sound " << &sound << " ewith " << sound.getBuffer()->getSampleCount() << std::endl;
                sound.play();
            }
        }

        // stop sounds that are not in the action state anymore
        for (auto &[action, pair] : sounds) {
            if (actions.find(action) == actions.end()) {
                auto& sound = sounds.at(action);
                if (sound.getStatus() == sf::Sound::Status::Playing){
                    std::cout << " stop sound" << std::endl;
                    sound.stop();
                }
            }
        }
    }
}
