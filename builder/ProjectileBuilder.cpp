//
// Created by Oskar Neuhuber on 08.01.23.
//

#include "ProjectileBuilder.h"
#include "../components/AnimatedSprite.h"
#include "../MathUtil.h"

ecs::EntityId ProjectileBuilder::buildBullet(const sf::Vector2f startPosition, const sf::Vector2f targetPosition, const RangedAttack attack, const ecs::EntityId shooter) const
{
    auto bullet = ecs.createEntity();

    const auto bulletTexture = textureManager.loadTexture("graphics/Bullet.png");
    auto sprite = AnimatedSprite{sf::Vector2i{11, 4}};

    //auto texture = AnimationTexture{bulletTexture, sf::seconds(INFINITY), std::vector<sf::Vector2i>{{0, 0}}};
    auto texture = AnimationTexture{bulletTexture, sf::seconds(INFINITY), std::vector<sf::IntRect>{{0, 0, 11,4}}};
    sprite.addTexture(Animations::Attack, std::move(texture));
    sprite.startAnimation(Animations::Attack);

    sprite.shape->setScale(2, 2);

    const auto angle = MathUtil::angleDegrees(targetPosition - startPosition);
    sprite.shape->setRotation(angle);

    const sf::FloatRect &bulletSize = sprite.shape->getGlobalBounds();
    const auto yOffset = bulletSize.height;
    const auto xOffset = startPosition.x > targetPosition.x ? bulletSize.width * 2 : 0;
    sprite.shape->setPosition(startPosition - sf::Vector2f{xOffset, yOffset});

    ecs.addComponent(bullet, Position{sprite.shape});
    ecs.addComponent(bullet, Drawable{sprite.shape});
    ecs.addComponent(bullet, Collider{sprite.shape, ColliderType::projectile});
    ecs.addComponent(bullet, std::move(sprite));

    sf::Vector2<float> direction = MathUtil::normalize(targetPosition - startPosition);
    ecs.addComponent(bullet, Velocity{direction * attack.speed});

    ecs.addComponent(bullet, FiredProjectile{shooter, attack.damage});

    // these two are only necessary to make the bullet be affected by the position system
    ecs.addComponent(bullet, Action{Action::attack});
    ecs.addComponent(bullet, CollisionState{});

    // give the bullet health, so it can be destroyed on collision or out of bounds
    ecs.addComponent(bullet, Health{1,1});
    ecs.addComponent(bullet, RespawnPoint{noRespawn});

    return 0;
}
