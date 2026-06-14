#pragma once
#include <SFML/Graphics.hpp>

class tree {
private:
    int maxDepth;
    sf::Vector2f startPos;
    float baseSize;

    void drawRecursive(sf::RenderTarget& target, sf::Vector2f A, sf::Vector2f B, int depth, sf::Color color) const;

public:
    tree(int depth, sf::Vector2f start, float size);
    
    void setDepth(int newDepth);
    
    void draw(sf::RenderTarget& target) const;
};