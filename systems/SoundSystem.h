//
// Created by one on 25.01.2023.
//

#ifndef CPP_METROIDVANIA_SOUNDSYSTEM_H
#define CPP_METROIDVANIA_SOUNDSYSTEM_H

#include "../components/ActionState.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
class SoundSystem : public ecs::System {
  public:
    void update();
};

#endif // CPP_METROIDVANIA_SOUNDSYSTEM_H
