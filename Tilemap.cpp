#include "Tilemap.h"

Tilemap::Tilemap() {
    scaleFactor = 1;
}

void Tilemap::parse() {
    // load project
    ldtk::Project project; 
    project.loadFromFile(path_to_resources);

    // get world 
    const ldtk::World& world = project.getWorld(); 

    // get level 
    const ldtk::Level& level_0 = world.getLevel(0); 
    std::cout << level_0.name << std::endl; 

    // get Layer
    const ldtk::Layer& layer_0 = level_0.getLayer("Wall_shadows"); 
    // TODO: get vectors with all layers 
    std::cout << layer_0.getName() << std::endl; 

    // retrieve the tiles of the layer 
    for (const auto& tile : layer_0.allTiles()) {
        sf::Texture texture; 
        sf::Sprite sprite; 
        //auto tex_rect = tile.getTextureRect(); 
        auto position = tile.getPosition(); 
        texture.loadFromFile(path_to_graphics + layer_0.getTileset().path); 
        std::cout << layer_0.getTileset().path << std::endl; 
        sprite.setPosition(position.x, position.y);
        sprite.setTexture(texture); 
    


                // todo: retrieve textures first, create vertex array to draw 
    }

    

  




    
    
    
  
    

    

  


}