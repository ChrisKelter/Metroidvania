//
// Created by chris on 26.11.2022.
//

#ifndef CPP_METROIDVANIA_PLAYERBUILDER_H
#define CPP_METROIDVANIA_PLAYERBUILDER_H

#include "../TextureManager.h"
#include "../components/components.h"
#include "../components/AnimatedSprite.h"
#include "../components/Persistable.h"
#include "../SerializationUtil.h"

#include "Builder.h"

class PlayerBuilder : public Builder {
  public:
    ecs::EntityId build(sf::Vector2f position, sf::Vector2f scale);
    PlayerBuilder(ecs::ECS &ecs, TextureManager &textureManager, SoundManager& soundManager);
  private:
    TextureManager &textureManager;
    SoundManager &soundManager;
};

#endif // CPP_METROIDVANIA_PLAYERBUILDER_H
