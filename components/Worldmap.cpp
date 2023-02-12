//
// Created by Kristina Magnussen on 08.01.2023
//

#include "Worldmap.h"

Worldmap::Worldmap(const ecs::EntityId worldmap, const ecs::EntityId player) : worldmap(worldmap), player(player)
{
    mapWindow.setFillColor(sf::Color(255, 255, 255, 200));
    mapWindow.setSize({1000, 600});
    mapWindow.setPosition({0, 0});
}

void Worldmap::update(const ecs::ECS &ecs)
{
    mapBlocks = ecs.getComponent<Submaps>(worldmap).submaps;
    levels = ecs.getComponent<Submaps>(worldmap).levels;
    mapState = ecs.getComponent<WorldmapState>(worldmap);
}

void Worldmap::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    int xOffset = 50;
    int yOffset = 200;
    int count = 0;

    if (mapState == WorldmapState::visible) {

        target.draw(mapWindow);

        for (int level : levels) {
            if (auto search = mapBlocks.find(level); search != mapBlocks.end()) {
                auto &blocks = mapBlocks.at(level);

                for (auto block : blocks) {
                    sf::Vector2f pos = block.getPosition();
                    block.setPosition(pos.x + xOffset, pos.y + yOffset);
                    target.draw(block);
                }
                count = count + 1;
                if (count == 4) {
                    yOffset = 300;
                } else if (count > 4) {
                    xOffset = xOffset - 230;
                    yOffset = 300;
                } else {
                    xOffset = xOffset + 230;
                }

            } else {
                return;
            }
        }
    }
}
