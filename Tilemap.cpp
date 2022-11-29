// Taken from github file examples of sfml loader and modified

#include "Tilemap.h"


Tilemap::Tilemap() {
    scaleFactor = 1;
}

void Tilemap::parse()
{
    ldtk::Project project;
    project.loadFromFile(path_to_resources);

    // get world
    const ldtk::World &world = project.getWorld();

    // get level
    const ldtk::Level &level_0 = world.getLevel(0);
    std::cout << level_0.name << std::endl;

    // load the TileMap
    Tilemap tilemap(level_0);
}

Tilemap::Textures& Tilemap::Textures::instance()
{
    static Textures instance;
    return instance;
}

sf::Texture& Tilemap::Textures::get(const std::string &name) 
{
    auto &data = instance().data;
    if (data.count(name) == 0) {
        std::cout << path << std::endl;
        data[name].loadFromFile(Tilemap::path + name);
    }
    return instance().data.at(name);
}

Tilemap::Layer::Layer(const ldtk::Layer &layer, sf::RenderTexture &render_texture) : m_render_texture(render_texture)
{
    m_tileset_texture = &Textures::get(layer.getTileset().path);
    m_vertex_array.resize(layer.allTiles().size() * 4);
    m_vertex_array.setPrimitiveType(sf::PrimitiveType::Quads);
    int i = 0;
    

    for (const ldtk::Tile &tile : layer.allTiles()) {
        for (int j = 0; j < 4; ++j) {
            m_vertex_array[i * 4 + j].position.x = tile.getVertices().at(j).pos.x;
            m_vertex_array[i * 4 + j].position.y = tile.getVertices().at(j).pos.y;
            m_vertex_array[i * 4 + j].texCoords.x = static_cast<float>(tile.getVertices().at(j).tex.x);
            m_vertex_array[i * 4 + j].texCoords.y = static_cast<float>(tile.getVertices().at(j).tex.y);
        }
        i++;
    }
}

void Tilemap::Layer::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
    states.texture = m_tileset_texture;
    m_render_texture.clear(sf::Color::Transparent);
    m_render_texture.draw(m_vertex_array, states);
    m_render_texture.display();
    target.draw(sf::Sprite(m_render_texture.getTexture()), states);
}

std::string Tilemap::path;

Tilemap::Tilemap(const ldtk::Level &level)
{
    load(level);
}

void Tilemap::load(const ldtk::Level &level)
{
    m_layers.clear();
    for (const ldtk::Layer &layer : level.allLayers()) {
        if (layer.getType() == ldtk::LayerType::AutoLayer || layer.getType() == ldtk::LayerType::IntGrid) {
            m_layers.insert({layer.getName(), {layer, m_render_texture}});
        }
    }
    m_render_texture.create(level.size.x, level.size.y);
}


const Tilemap::Layer& Tilemap::getLayer(const std::string &name) 
{
    return m_layers.at(name);
}
