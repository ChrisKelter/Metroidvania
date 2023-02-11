//
// Created by Kristina Magnussen on 08.01.2023
//

#include "Worldmap.h"

Worldmap::Worldmap(const ecs::EntityId player)
    : player(player)
{
        
}

bool Worldmap::hasSubmap(int level)
{
    return textures.contains(level);
}

void Worldmap::addSubmap(int level, std::shared_ptr<sf::Texture> tex)
{
    if (!hasSubmap(level)) {
        textures.insert(std::pair{level, tex});
    }
}

void Worldmap::update(const ecs::ECS &ecs)
{

}

void Worldmap::draw(sf::RenderTarget &target, sf::RenderStates states) const
{

}
