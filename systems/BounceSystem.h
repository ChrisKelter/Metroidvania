//
// Created by Oskar Neuhuber on 26.10.22.
//
#pragma once

#include "../components/components.h"
#include "../ecs/ECS.h"
#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Graphics/Rect.hpp>

class BounceSystem : public ecs::System {
  private:
    float damping = .95f;
    sf::FloatRect bounds;
    sf::SoundBuffer buffer;

  public:
    void SetBounds(sf::FloatRect const &BouncingBounds) { bounds = BouncingBounds; }
    void Init() { buffer.loadFromFile("../resources/sound/bounce.wav"); }
    void Update();
};
