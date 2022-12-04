//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "HudBuilder.h"
#include "../components/HealthBar.h"
HudBuilder::HudBuilder(ecs::ECS &ecs) : Builder(ecs) {}
void HudBuilder::build(ecs::EntityId player)
{
    std::shared_ptr<HudElement> healthBar =
        std::make_shared<HealthBar>(HealthBar{player, sf::Vector2f{0, 0}, sf::Vector2f{200, 50}});
    ecs.addComponent(ecs.createEntity(), std::move(healthBar));
}
