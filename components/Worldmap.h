//
// Created by Kristina Magnussen on 08.01.2023
//

#pragma once

#include "../ecs/ECS.h"
#include "../components/components.h"
#include "../systems/WorldmapSystem.h"
#include "../builder/TileBuilder.h"
#include "../Tilemap.h"


class Worldmap : public WorldmapElement {
  public:
    Worldmap(const ecs::EntityId player);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
    bool hasSubmap(int level);
    void addSubmap(int level, std::vector<sf::RectangleShape> minimapBlocks);
    //void createMapTexture(std::vector<sf::RectangleShape> minimapBlocks, int level); 
    

  private:
    const ecs::EntityId player; 
    std::map<int, std::vector<sf::RectangleShape>> submaps;
}; 



