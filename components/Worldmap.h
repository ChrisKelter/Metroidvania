//
// Created by Kristina Magnussen on 08.01.2023
//

#pragma once

#include "../Tilemap.h"
#include "../builder/TileBuilder.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../systems/WorldmapSystem.h"

class Worldmap : public WorldmapElement {
  public:
    Worldmap(const ecs::EntityId worldmap, const ecs::EntityId player);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId player;
    const ecs::EntityId worldmap;
    std::map<int, std::vector<sf::RectangleShape>> mapBlocks;
    std::vector<int> levels; 
    sf::RectangleShape mapWindow; 
    sf::RectangleShape playerShape; 
    WorldmapState mapState; 

};
