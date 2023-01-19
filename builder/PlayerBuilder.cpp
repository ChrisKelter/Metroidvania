//
// Created by chris on 26.11.2022.
//

#include "PlayerBuilder.h"
#include "../SerializationUtil.h"

PlayerBuilder::PlayerBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), textureManager(textureManager) { }

ecs::EntityId PlayerBuilder::build(sf::Vector2f position, sf::Vector2f scale= {1,1})
{
    const ecs::EntityId player = ecs.createEntity();
    const auto walk = textureManager.loadTexture("graphics/Walk.png");
    auto walkAnimation = AnimationTexture{
        walk,
        sf::milliseconds(500),
        std::vector<sf::Vector2i>{{4,13},{52,13},{99,13},{147,13},{195,13},{243,13}}
    };
    const auto idle = textureManager.loadTexture("graphics/Idle2.png");
    auto idleAnimation = AnimationTexture{
        idle,
        sf::milliseconds(1000),
        std::vector<sf::Vector2i>{{3,13},{51,13},{99,13},{147,13},{195,13},{243,13}}
    };

    const auto attack = textureManager.loadTexture("graphics/Walk_attack.png");
    auto attackAnimation = AnimationTexture{
        attack,
        sf::milliseconds(1000),
        std::vector<sf::Vector2i>{{3,13},{51,13},{99,13},{147,13},{195,13},{243,13}}
    };

    // TODO: Fix size, as player is bigger while attacking
    auto animatedSprite = AnimatedSprite{sf::Vector2i{25,35}};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.startAnimation(Animations::Idle);

    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(scale);

    ecs.addComponent(player, Position{animatedSprite.shape});
    ecs.addComponent(player, Drawable{animatedSprite.shape});
    ecs.addComponent(player, Collider{animatedSprite.shape, ColliderType::player});
    ecs.addComponent(player, std::move(animatedSprite));
    ecs.addComponent(player, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(player, Action::none);
    ecs.addComponent(player, Physics{40.0f, sf::Vector2f{0,0}, sf::Vector2f{1000, 1000}, sf::milliseconds(100)});
    ecs.addComponent(player, CollisionState{});
    ecs.addComponent(player, Health{100});
    ecs.addComponent(player, RespawnPoint{position});
    ecs.addComponent(player, MeleeAttack{30, 15});



    const std::string instanceId =  std::to_string(player); // TODO Load from tilemap
    // TODO: make more generic and move to a separate class
    ecs.addComponent(
        player,
        Persistable{instanceId,
                    [this, player]() {
                        const float health = ecs.getComponent<Health>(player).current;
                        const auto &position = ecs.getComponent<Position>(player)->getPosition();
                        return toml::table{{"health", health}, {"position", toml::array{position.x, position.y}}};
                    },
                    [this, player](toml::table saveData) {
                        const auto health = SerializationUtil::asFloat(saveData["health"]);
                        const float posX = SerializationUtil::asFloat(saveData["position"][0]);
                        const float posY = SerializationUtil::asFloat(saveData["position"][1]);
                        ecs.getComponent<Health>(player).current = health;
                        ecs.getComponent<Position>(player)->setPosition(posX, posY);
                    }});

    return player;
}
