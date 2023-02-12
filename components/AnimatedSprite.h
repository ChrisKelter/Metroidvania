//
// Created by chris on 27.11.2022.
//

#ifndef CPP_METROIDVANIA_ANIMATEDSPRITE_H
#define CPP_METROIDVANIA_ANIMATEDSPRITE_H

#include "../ecs/ECS.h"
#include "components.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <memory>
#include <utility>

enum class Animations {
    Idle,
    Walk,
    Attack,
    Run,
    Spell,
    noAnimation
};

struct TexturePosition {
    sf::Vector2i topLeft;
    sf::Vector2i bottomRight;

    sf::IntRect getRect() {
        int width = bottomRight.x - topLeft.x;
        int height = bottomRight.y - topLeft.y;
        return sf::IntRect{topLeft.x, topLeft.y, width, height};
    }
};


class AnimationTexture {
  private:
    std::shared_ptr<sf::Texture> texture{};
    sf::Time duration = sf::Time::Zero;
    std::vector<sf::IntRect> textureRects{};
    sf::Time switchTime{};
  public:
    AnimationTexture() = default;
    AnimationTexture(std::shared_ptr<sf::Texture>  texture, sf::Time duration, const std::vector<sf::IntRect>& textureRects);
    AnimationTexture(std::shared_ptr<sf::Texture>  texture, sf::IntRect textureRect);
    sf::Time getSwitchTime() {return switchTime;};
    std::shared_ptr<sf::Texture> getTexture() {return texture;};
    sf::IntRect getRect(size_t n) {return textureRects.at(n);}
    int getTotalFrames() {return (int)textureRects.size();};
};

class AnimatedSprite {
  private:
    std::map<Animations, AnimationTexture> textures{};
    sf::Time totalTime = sf::Time::Zero;
    AnimationTexture currentTexture{};
    Animations currentAnimation = Animations::noAnimation;
    int currentFrame = 0;
    bool initialized = false;
    sf::Vector2<bool> detectCollision(const ecs::ECS &ecs, const std::vector<ecs::EntityId>& tiles, sf::Vector2f deltaPosition);
    sf::Vector2f calculateDeltaOfResize(sf::IntRect previousTextureRect, sf::IntRect newTextureRect);

  public:
    std::shared_ptr<sf::Sprite> shape{};
    explicit AnimatedSprite();
    void startAnimation(Animations animation, const ecs::ECS &ecs);
    void startAnimation(Animations animation, const ecs::ECS &ecs, std::vector<ecs::EntityId> tiles);
    void addTexture(Animations animations, AnimationTexture &&animationTexture);
    void update(sf::Time dt, const ecs::ECS &ecs, std::vector<ecs::EntityId> tiles);
    Animations getAnimation() { return currentAnimation;};
};

#endif // CPP_METROIDVANIA_ANIMATEDSPRITE_H
