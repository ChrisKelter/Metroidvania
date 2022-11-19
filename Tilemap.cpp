#include "Tilemap.h"

Tilemap::Tilemap() {
    scaleFactor = 1;
}

auto Tilemap::TilemapTextures::instance() -> TilemapTextures& {
    static TilemapTextures instance;
    return instance;
}

auto Tilemap::TilemapTextures::get(const std::string& name) -> sf::Texture& {
    // TODO: replace path_to_graphics with path 
    std::string path_to_graphics = "../resources/tilemap/";
    auto& data = instance().data;
    // checks if texture instance already exists, otherwise it is loaded 
    if (data.count(name) == 0)
        data[name].loadFromFile(path_to_graphics+name);
    return instance().data.at(name);
}


void Tilemap::TilemapLayer::initLayer(ldtk::Layer& layer) {
    layer_tex = &TilemapTextures::get(layer.getTileset().path);
    vertex_array.setPrimitiveType(sf::PrimitiveType::Quads); 
    // resize the vertex array to the size of the tile map 
    vertex_array.resize(layer.allTiles().size() * 4); 

    // now populate the vertex array with all the respective tiles 
    // iterate through all tiles 
    /*
    for (const auto& tile : layer.allTiles()) {
        for (unsigned int i=0; i < layer.allTiles().size().x; i++)
    }
    */
}

auto Tilemap::getLayer(const std::string& name) const -> const TilemapLayer& {
    return map_layers.at(name);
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
    const Tilemap::TilemapLayer& layer_0 = getLayer("Wall_shadows"); 
    // const ldtk::Layer& layer_0 = level_0.getLayer("Wall_shadows"); 
    // TODO: get vectors with all layers 

    //initLayer(layer_0); 

    

    // retrieve the tiles of the layer 
    /*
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
    */

    

  




    
    
    
  
    
  


}