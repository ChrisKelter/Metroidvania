//
// Created by Oskar Neuhuber on 08.01.23.
//

#include "ProjectileBuilder.h"
#include "../MathUtil.h"
#include "../components/ActionState.h"
#include "../components/AnimatedSprite.h"

ecs::EntityId ProjectileBuilder::buildBullet(const sf::Vector2f startPosition, const sf::Vector2f targetPosition,
                                             const RangedAttack attack, const ecs::EntityId shooter) const
{
    auto scale = sf::Vector2f{2, 2};
    const std::string texturePath = "graphics/Bullet.png";
    auto textureRect = sf::IntRect{0, 0, 11, 4};

    return buildProjectile({startPosition, targetPosition, attack, shooter, scale, texturePath, textureRect});
}

ecs::EntityId ProjectileBuilder::buildFireball(sf::Vector2f startPosition, sf::Vector2f targetPosition,
                                               RangedAttack attack, ecs::EntityId shooter) const
{
    auto scale = sf::Vector2f{0.125, 0.125};
    const std::string texturePath = "graphics/Fireball.png";
    auto textureRect = sf::IntRect{0, 0, 512, 270};

    return buildProjectile({startPosition, targetPosition, attack, shooter, scale, texturePath, textureRect});
}

ecs::EntityId ProjectileBuilder::buildProjectile(const ProjectileOptions &po) const
{
    auto projectile = ecs.createEntity();

    const auto texture = textureManager.loadTexture(po.texturePath);
    auto sprite = AnimatedSprite{};

    auto animationTexture = AnimationTexture{texture, sf::seconds(INFINITY), std::vector<sf::IntRect>{po.textureRect}};
    sprite.addTexture(Animations::Attack, std::move(animationTexture));

    sprite.shape->setScale(po.scale);
    sprite.startAnimation(Animations::Attack, ecs);

    const auto angle = MathUtil::angleDegrees(po.targetPosition - po.startPosition);
    sprite.shape->setRotation(angle);

    const sf::FloatRect &size = sprite.shape->getGlobalBounds();
    const auto yOffset = size.height;
    const auto xOffset = po.startPosition.x > po.targetPosition.x ? size.width * 2 : 0;
    sprite.shape->setPosition(po.startPosition - sf::Vector2f{xOffset, yOffset});

    ecs.addComponent(projectile, Position{sprite.shape});
    ecs.addComponent(projectile, Drawable{sprite.shape});
    ecs.addComponent(projectile, Collider{sprite.shape, ColliderType::projectile});
    ecs.addComponent(projectile, std::move(sprite));

    sf::Vector2<float> direction = MathUtil::normalize(po.targetPosition - po.startPosition);
    ecs.addComponent(projectile, Velocity{direction * po.attack.speed});

    ecs.addComponent(projectile, FiredProjectile{po.shooter, po.attack.damage});

    // these are only necessary to make the projectile be affected by the position system
    ecs.addComponent(projectile, ActionState{Action::attack});
    ecs.addComponent(projectile, CollisionState{});

    // give the projectile health, so it can be destroyed on collision or out of bounds
    ecs.addComponent(projectile, Health{1, 1});
    ecs.addComponent(projectile, RespawnPoint{noRespawn});
    return projectile;
}
