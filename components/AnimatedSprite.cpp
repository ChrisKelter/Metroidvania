//
// Created by chris on 27.11.2022.
//

#include "AnimatedSprite.h"

#include <utility>

/*
AnimationTexture::AnimationTexture(std::shared_ptr<sf::Texture> texture, sf::Vector2i position) :
      AnimationTexture(std::move(texture), sf::Time::Zero, std::vector<sf::Vector2i>{position}) {}


AnimationTexture::AnimationTexture(std::shared_ptr<sf::Texture> texture, sf::Time duration, std::vector<sf::Vector2i> positions) :
texture(std::move(texture)), duration(duration), positions(positions) {
    switchTime = sf::seconds(duration.asSeconds() / (float)positions.size());
}
*/
AnimationTexture::AnimationTexture(std::shared_ptr<sf::Texture> texture, sf::IntRect textureRect) :
      AnimationTexture(std::move(texture), sf::Time::Zero, std::vector<sf::IntRect>{textureRect})
{}

AnimationTexture::AnimationTexture(std::shared_ptr<sf::Texture> texture, sf::Time duration, const std::vector<sf::IntRect>& textureRects) :
texture(std::move(texture)), duration(duration), textureRects(textureRects)
{
    switchTime = sf::seconds(duration.asSeconds() / float (textureRects.size()));
}

AnimatedSprite::AnimatedSprite()
{
    shape = std::make_shared<sf::Sprite>();
}

void AnimatedSprite::addTexture(Animations animation, AnimationTexture &&animationTexture)
{
    textures.insert(std::pair<Animations, AnimationTexture>(animation, animationTexture));
}

void AnimatedSprite::startAnimation(Animations animation)
{
    if (animation == currentAnimation || animation == Animations::noAnimation) {
        return ;
    }

    totalTime = sf::Time::Zero;
    currentTexture = textures.at(animation);
    currentFrame = 0;
    currentAnimation = animation;
    shape->setTexture(*currentTexture.getTexture());
    if (!initialized) {
        initialized = true;
        shape->setTextureRect(currentTexture.getRect(currentFrame));
    }
    else {
        auto previousTextureRect = shape->getTextureRect();
        auto newTextureRect = currentTexture.getRect(currentFrame);
        shape->move(0, -1* shape->getScale().y * float (newTextureRect.height - previousTextureRect.height));
        shape->setTextureRect(newTextureRect);
    }

}

void AnimatedSprite::update(sf::Time dt)
{
    if (currentAnimation == Animations::noAnimation) {
        return ;
    }


    totalTime += dt;
    if (totalTime >= currentTexture.getSwitchTime()) {
        totalTime -= currentTexture.getSwitchTime();
        currentFrame = (currentFrame +1) % currentTexture.getTotalFrames();   // currentFrame % size

        //const auto rect = sf::IntRect{currentTexture.getPosition(currentFrame), shapeSize};
        //shape->setTextureRect(rect);
        auto previousTextureRect = shape->getTextureRect();
        auto newTextureRect = currentTexture.getRect(currentFrame);
        shape->move(0, -1* shape->getScale().y * float (newTextureRect.height - previousTextureRect.height));
        shape->setTextureRect(newTextureRect);    //new using  rect from texture
    }
}