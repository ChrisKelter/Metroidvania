//
// Created by chris on 27.11.2022.
//

#ifndef CPP_METROIDVANIA_ANIMATEDSPRITE_H
#define CPP_METROIDVANIA_ANIMATEDSPRITE_H

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <memory>
#include <iostream>
#include <utility>

enum class Animations {
    Idle,
    Walk,
    Attack,
    Run,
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
    //std::vector<sf::Vector2i> positions{};    // top/moveLeft position (width from shape)
    std::vector<sf::IntRect> textureRects{};
    sf::Time switchTime{};
  public:
    AnimationTexture() = default;
    //AnimationTexture(std::shared_ptr<sf::Texture> texture, sf::Time duration, std::vector<sf::Vector2i> positions);
    //AnimationTexture(std::shared_ptr<sf::Texture> texture, sf::Vector2i position);
    AnimationTexture(std::shared_ptr<sf::Texture>  texture, sf::Time duration, const std::vector<sf::IntRect>& textureRects);
    AnimationTexture(std::shared_ptr<sf::Texture>  texture, sf::IntRect textureRect);
    AnimationTexture(std::shared_ptr<sf::Texture>  texture, sf::Time duration, std::vector<TexturePosition> texturePosition);
    AnimationTexture(std::shared_ptr<sf::Texture>  texture, TexturePosition texturePosition);
    sf::Time getSwitchTime() {return switchTime;};
    std::shared_ptr<sf::Texture> getTexture() {return texture;};
    //sf::Vector2i getPosition(size_t n) {return positions.at(n);};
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
    sf::Vector2i shapeSize{};

  public:
    std::shared_ptr<sf::Sprite> shape{};
    explicit AnimatedSprite(sf::Vector2i size);
    void startAnimation(Animations animation);
    void addTexture(Animations animations, AnimationTexture &&animationTexture);
    void update(sf::Time dt);
    Animations getAnimation() { return currentAnimation;};
};

#endif // CPP_METROIDVANIA_ANIMATEDSPRITE_H
