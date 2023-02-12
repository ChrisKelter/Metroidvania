//
// Created by Kristina Magnussen on 08.01.2023
//

#pragma once

#include "../ecs/ECS.h"
#include "../components/components.h"
#include "../systems/MinimapSystem.h"
#include "../builder/TileBuilder.h"
#include "../Tilemap.h"


class Minimap : public MinimapElement {
  public:
    Minimap(const ecs::EntityId player, const std::vector<TextureTile> tiles, const std::vector<TextureEntity> entities);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
    std::vector<sf::RectangleShape> getMinimapBlocks() { return minimapBlocks; };

  private:
    const ecs::EntityId player; 
    const std::vector<TextureTile> tiles; 
    const std::vector<TextureEntity> entities; 
    sf::RectangleShape mapWindow;
    sf::RectangleShape playerShape; 
    std::vector<sf::RectangleShape> minimapBlocks;

    void createMinimapBlocks(); 
    void createEntities(); 
    void createPlayer(); 

}; 



