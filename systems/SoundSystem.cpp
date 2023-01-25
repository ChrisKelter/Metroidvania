//
// Created by one on 25.01.2023.
//

#include "SoundSystem.h"
void SoundSystem::update()
{
    for (const auto entity : entities) {
        auto sounds = getComponent<SoundComponent>(entity).sounds;
        auto actions = getComponent<ActionState>(entity).getActions();

        for (const auto &action : actions) {
            const auto find = sounds.find(action);
            if (find == sounds.end())
                continue; // no sound for this action

            auto &[path, sound] = find->second;

            const auto initialized = sound.getBuffer() != nullptr;
            if (initialized) {
                if (sound.getStatus() != sf::Sound::Status::Playing) {
                    sound.play();
                }
            } else {
                sf::SoundBuffer buffer; // TODO, buffer should be stored in assetmanager like textures
                buffer.loadFromFile(path);
                sound.setBuffer(buffer);
                sound.play();
            }
        }

        // stop sounds that are not in the action state anymores
        for (auto &[action, pair] : sounds) {
            if (actions.find(action) == actions.end()) {
                pair.second.stop();
            }
        }
    }
}
