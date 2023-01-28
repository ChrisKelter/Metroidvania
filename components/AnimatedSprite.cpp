//
// Created by chris on 27.11.2022.
//

#include "AnimatedSprite.h"
#include "../ecs/ECS.h"
#include "components.h"

#include <utility>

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

void AnimatedSprite::startAnimation(Animations animation, const ecs::ECS &ecs, std::vector<ecs::EntityId> tiles) {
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
        auto deltaPosition = calculateDeltaOfResize(previousTextureRect, newTextureRect);
        // -1 because direction is inverted to the resize change (if we get smaller, object needs to be moved down)
        // to move down we need a positive value
        shape->move(0, -1 * deltaPosition.y);
        shape->setTextureRect(newTextureRect);

        auto collision = detectCollision(ecs, tiles, deltaPosition);
        if (collision.x) {
            shape->move(  shape->getScale().x > 0 ? -1 * deltaPosition.x : deltaPosition.x, 0);   // if collision on x axis then move
        }
    }
}



void AnimatedSprite::startAnimation(Animations animation, const ecs::ECS &ecs)
{
    startAnimation(animation, ecs, std::vector<ecs::EntityId>{});
}

void AnimatedSprite::update(sf::Time dt, const ecs::ECS &ecs, std::vector<ecs::EntityId> tiles)
{
    if (currentAnimation == Animations::noAnimation) {
        return ;
    }

    totalTime += dt;
    if (totalTime >= currentTexture.getSwitchTime()) {
        totalTime -= currentTexture.getSwitchTime();
        currentFrame = (currentFrame +1) % currentTexture.getTotalFrames();   // currentFrame % size

        auto previousTextureRect = shape->getTextureRect();
        auto newTextureRect = currentTexture.getRect(currentFrame);
        auto deltaPosition = calculateDeltaOfResize(previousTextureRect, newTextureRect);
        // -1 because direction is inverted to the resize change (if we get smaller, object needs to be moved down)
        // to move down we need a positive value
        shape->move(0, -1 * deltaPosition.y);
        shape->setTextureRect(newTextureRect);    //new using  rect from texture

        auto collision = detectCollision(ecs, tiles, deltaPosition);
        if (collision.x) {
            shape->move(  shape->getScale().x > 0 ? -1 * deltaPosition.x : deltaPosition.x, 0);   // if collision on x axis then move
        }
    }
}

sf::Vector2<bool> AnimatedSprite::detectCollision(const ecs::ECS &ecs, const std::vector<ecs::EntityId>& tiles, sf::Vector2f deltaPosition) {
    if (deltaPosition.x <= 0 && deltaPosition.y <= 0) {
        return {false, false};
    }

    auto playerXCollider = sf::FloatRect{shape->getGlobalBounds()};
    playerXCollider.height -= deltaPosition.y;  // remove high change
    playerXCollider.top -= -1 * deltaPosition.y; // move back to origin

    auto playerYCollider = sf::FloatRect{shape->getGlobalBounds()};
    playerYCollider.width -= deltaPosition.x;

    sf::Vector2<bool> result{false, false};
    for (auto tile : tiles) {
        auto tileCollider = ecs.getComponent<Collider>(tile);
        if(tileCollider.type != ColliderType::ground)
            continue;
        // collision on Y and object is greater than before
        if (playerYCollider.intersects(tileCollider->getGlobalBounds()) && deltaPosition.y > 0) {
            result.y = true;    // state that we have a collision
        }

        // collision on X and object is greater than before
        if (playerXCollider.intersects(tileCollider->getGlobalBounds()) && deltaPosition.x > 0) {
            result.x = true;
        }

        if (result.x && result.y) return result;
    }
    return result;
}

sf::Vector2f AnimatedSprite::calculateDeltaOfResize(sf::IntRect previousTextureRect, sf::IntRect newTextureRect)
{
    return {
        std::fabs(shape->getScale().x) * float (newTextureRect.width - previousTextureRect.width) ,
        std::fabs(shape->getScale().y) * float (newTextureRect.height - previousTextureRect.height)
    };
}
