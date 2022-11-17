#include <vector>
#include <map>
#include <SFML/Graphics.hpp>
#include <LDtkLoader/Level.hpp>
#include <SFML/Graphics.hpp>

class Tilemap {
    public:
        Tilemap(); 
        std::string filepath; 
        float scaleFactor; 
        sf::Vector2f offset;

    private: 
        //getTextures(); 
        std::string path_to_resources = "../resources/tilemap/"; 
        
}; 