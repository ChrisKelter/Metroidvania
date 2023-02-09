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
    Minimap(const ecs::EntityId mapEntity, const ecs::EntityId player, const sf::Vector2f &position, const sf::Vector2f &size, const std::vector<TextureTile> tiles, const std::vector<TextureEntity> entities);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId map;
    const ecs::EntityId player; 
    const std::vector<TextureTile> tiles; 
    const std::vector<TextureEntity> entities; 
    sf::RectangleShape mapWindow;
    std::vector<sf::RectangleShape> minimapBlocks;
    sf::RectangleShape playerShape; 

    void createMinimapBlocks(); 
    void createEntities(); 
    void createPlayer(); 

}; 



