#include <LDtkLoader/Project.hpp>
#include <SFML/Graphics.hpp>
#include <map>
#include <vector>

class Tilemap {
  public:
    // static std::string path;

    Tilemap();
    void parse();

    std::string filepath;
    float scaleFactor;
    sf::Vector2f offset;
    // std::map<std::string, sf::Texture> t_data;
    // static auto getTextures(const std::string& name)  -> sf::Texture&;

    class TilemapTextures {
        TilemapTextures() = default;
        std::map<std::string, sf::Texture> data;
        static auto instance() -> TilemapTextures&;
    public:
        TilemapTextures(const TilemapTextures&) = delete;
        static auto get(const std::string& name)  -> sf::Texture&;
    };

    class TilemapLayer : public sf::Drawable {
        TilemapLayer(const ldtk::Layer &layer);
        void initLayer(ldtk::Layer& layer); 
        sf::Texture* layer_tex; 
        sf::VertexArray vertex_array;


    };

    auto Tilemap::getLayer(const std::string& name) const -> const TilemapLayer&; 

    private: 
        std::string path_to_resources = "../resources/tilemap/Typical_2D_platformer_example.ldtk";
        std::string path_to_graphics = "../resources/tilemap/";
        std::map<std::string, TilemapLayer> map_layers;
    
};
