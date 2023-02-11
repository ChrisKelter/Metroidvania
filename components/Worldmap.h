//
// Created by Kristina Magnussen on 08.01.2023
//

#pragma once

#include "../ecs/ECS.h"
#include "../components/components.h"
#include "../systems/MinimapSystem.h"
#include "../builder/TileBuilder.h"
#include "../Tilemap.h"


class Worldmap : public MinimapElement {
  public:
    Worldmap(const ecs::EntityId player);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
    bool hasSubmap(int level);
    void addSubmap(int level, std::shared_ptr<sf::Texture> tex);
  private:
    const ecs::EntityId player; 
    std::map<int, std::shared_ptr<sf::Texture>> textures;
}; 



