//
// Created by one on 25.01.2023.
//

#include "SoundSystem.h"
void SoundSystem::update()
{
    for (const auto entity : entities) {
        auto &soundComponent = getComponent<SoundComponent>(entity);
        auto &sounds = soundComponent.sounds;
        const auto &actions = getComponent<ActionState>(entity).getActions();

        for (const auto action : actions) {
            if(!sounds.contains(action))
                continue; // no sound for this action

            if(soundComponent.started.contains(action))
                continue; // sound already started

            auto &sound = sounds.at(action);

            if (sound.getStatus() != sf::Sound::Status::Playing) {
                std::cout << "play sound " << &sound << " with " << sound.getBuffer()->getSampleCount() << std::endl;
                sound.play();
                soundComponent.started.insert(action);
            }
        }

        // stop sounds that are not in the action state anymore
        for (auto &[action, sound] : sounds) {
            if (!actions.contains(action)) {
                sound.stop();
                soundComponent.started.erase(action);
            }
        }
    }
}
