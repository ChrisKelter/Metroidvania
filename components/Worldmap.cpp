//
// Created by Kristina Magnussen on 08.01.2023
//

#include "Worldmap.h"

Worldmap::Worldmap(const ecs::EntityId player) : player(player) {}

bool Worldmap::hasSubmap(int level)
{
    return submaps.contains(level);
}

void Worldmap::addSubmap(int level, std::vector<sf::RectangleShape> minimapBlocks)
{
    if (!hasSubmap(level)) {
        submaps.insert(std::pair{level, minimapBlocks});
    }
}

void Worldmap::update(const ecs::ECS &ecs) {}

/*
void Worldmap::createMapTexture(std::vector<sf::RectangleShape> minimapBlocks, int level)
{
    sf::RenderTexture renderTexture; 
    // = std::make_shared<sf::RenderTexture>(); 
 
    renderTexture.create(1000, 600);

    for (auto block : minimapBlocks) {
        renderTexture.draw(block);
    }
    renderTexture.display();
    auto texture = renderTexture.getTexture(); 

    addSubmap(level, texture);
}
*/

void Worldmap::draw(sf::RenderTarget &target, sf::RenderStates states) const {}
