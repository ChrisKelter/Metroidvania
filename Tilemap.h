// Taken from github file examples of ldtk loader and modified 
#include <LDtkLoader/Project.hpp>
#include <SFML/Graphics.hpp>
#include <map>
#include <vector>

class Tilemap {
  public:
    static std::string path;
    std::vector<sf::FloatRect> collisions;
    std::string path_to_resources = "../resources/tilemap/Typical_2D_platformer_example.ldtk";
    std::string path_to_graphics = "../resources/tilemap/";
    void parse(); 
    float scaleFactor;
    sf::Vector2f offset;
    Tilemap();


    class Textures {
        Textures() = default;
        std::map<std::string, sf::Texture> data;
        static Textures& instance();
        

      public:
        Textures(const Textures &) = delete;
        static sf::Texture& get(const std::string &name);
    };

    class Layer : public sf::Drawable {
        friend Tilemap;
        Layer(const ldtk::Layer &layer, sf::RenderTexture &render_texture);
        sf::Texture *m_tileset_texture;
        sf::RenderTexture &m_render_texture;
        sf::VertexArray m_vertex_array;
        void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    };

    explicit Tilemap(const ldtk::Level &level);
    void load(const ldtk::Level &level);
    const Layer& getLayer(const std::string &name);


  private:
    mutable sf::RenderTexture m_render_texture;
    std::map<std::string, Layer> m_layers;
    std::map<std::string, ldtk::Level> m_levels; 
};