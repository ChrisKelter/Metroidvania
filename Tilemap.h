#include <vector>
#include <map>
#include <SFML/Graphics.hpp>
#include <LDtkLoader/Project.hpp>
#include <SFML/Graphics.hpp>


class Tilemap {
    public:
        Tilemap(); 
        void parse(); 
        std::string filepath; 
        float scaleFactor; 
        sf::Vector2f offset;
        //std::map<std::string, sf::Texture> t_data;
        //static auto getTextures(const std::string& name)  -> sf::Texture&;



    private: 
        std::string path_to_resources = "../resources/tilemap/Typical_2D_platformer_example.ldtk"; 
        std::string path_to_graphics = "../resources/tilemap/"; 
        
}; 



